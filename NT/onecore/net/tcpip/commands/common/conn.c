#include <windows.h>
#include <winsock2.h>
#include <ws2tcpip.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>
#include "tcpcmd.h"
#include "tftp.h"

/* External from other translation units */
extern unsigned int NlsPutMsgA(unsigned int param_1, unsigned int param_2);
unsigned long NumRetrans = 0;

void __cdecl cn_send(conn *c, char *buf, int len);
int __cdecl cn_retrans(conn *c, int force);
int __cdecl ProcessOack(conn *c, tftp *pkt);

void __cdecl cn_swab(tftp *p, int direction)
{
    unsigned short value;

    if (direction == SWAB_TO_HOST) {
        value = ntohs(p->fp_opcode);
        p->fp_opcode = value;
        if (value >= TFTP_DATA && value <= TFTP_ERROR) {
            p->fp_blkno = ntohs(p->fp_blkno);
        }
    } else if (direction == SWAB_TO_NET) {
        if (p->fp_opcode >= TFTP_DATA && p->fp_opcode <= TFTP_ERROR) {
            p->fp_blkno = htons(p->fp_blkno);
        }
        p->fp_opcode = htons(p->fp_opcode);
    }
}

char * __cdecl strsave(const char *src)
{
    size_t len;
    char *copy;

    len = strlen(src);
    copy = (char *)malloc(len + 1);
    if (copy != NULL) {
        strcpy_s(copy, len + 1, src);
    }
    return copy;
}

void __cdecl logpkt(char *addr, int addrlen, SOCKADDR_STORAGE *direction,
                    int buf, int len)
{
    WCHAR name[1025];
    int i;
    int remaining;
    int count;
    unsigned char *p;

    (void)addrlen;
    (void)direction;

    if (GetNameInfoW((struct sockaddr *)addr, (socklen_t)addrlen,
                     name, 1025, NULL, 0, 2) != 0) {
        wcscpy_s(name, 1025, L"Unknown");
    }

    NlsPutMsgA(2, 0x11);
    NlsPutMsgA(2, 0x12);

    remaining = len;
    p = (unsigned char *)buf;

    while (remaining > 0) {
        count = (remaining < 17) ? remaining : 16;

        for (i = 0; i < count; i++) {
            fprintf(__acrt_iob_func(2), "%02X ", p[i]);
        }
        for (i = count; i < 17; i++) {
            fputs("   ", __acrt_iob_func(2));
        }
        for (i = 0; i < count; i++) {
            unsigned char ch = p[i];
            putc(isprint(ch) ? ch : '.', __acrt_iob_func(2));
        }
        putc('\n', __acrt_iob_func(2));

        p += count;
        remaining -= count;
    }
}

void __cdecl cn_send(conn *c, char *buf, int len)
{
    int sent;
    time_t now;

    sent = sendto(c->netfd, buf, len, 0,
                  (struct sockaddr *)&c->fhost, c->fhostlen);
    if (sent > 0 && c->outtrace != 0) {
        logpkt((char *)&c->fhost, c->fhostlen, (SOCKADDR_STORAGE *)1, sent, len);
    }

    c->last_sent = buf;
    c->last_len = len;
    now = time(NULL);
    c->nxt_retrans = (long)(now + c->timeout);
}

void __cdecl cn_ack(conn *c)
{
    tftp *pkt;

    pkt = (tftp *)c->last_sent;
    pkt->fp_opcode = TFTP_ACK;
    pkt->fp_blkno = c->block_num;
    cn_swab(pkt, SWAB_TO_NET);
    cn_send(c, (char *)pkt, 4);
    c->retrans = 0;
    c->block_num++;
}

void __cdecl cn_close(conn *c)
{
    closesocket(c->netfd);
    if (c->cur_pkt != NULL) {
        free(c->cur_pkt);
    }
    if (c->last_sent != NULL) {
        free(c->last_sent);
    }
    if (c->last_rcv != NULL && c->last_rcv != c->cur_pkt) {
        free(c->last_rcv);
    }
    if (c->file != NULL) {
        free(c->file);
    }
    if (c->c_mode != NULL) {
        free(c->c_mode);
    }
    free(c);
}

void __cdecl cn_err_UTF8(conn *c, int error_code, int dstlen,
                         const char *msg, struct sockaddr *dst)
{
    unsigned short *pkt;
    int msglen;
    int sent;

    pkt = (unsigned short *)malloc(MAX_PKT_SIZE);
    if (pkt == NULL) {
        return;
    }

    pkt[0] = TFTP_ERROR;
    pkt[1] = (unsigned short)error_code;

    msglen = (int)strlen(msg);
    if (msglen > 0x597) {
        msglen = 0x597;
    }

    strncpy_s((char *)(pkt + 2), 0x598, msg, msglen);
    ((char *)pkt)[msglen + 4] = '\0';

    cn_swab((tftp *)pkt, SWAB_TO_NET);

    sent = sendto(c->netfd, (char *)pkt, msglen + 5, 0, dst, dstlen);
    if (sent > 0 && c->outtrace != 0) {
        logpkt((char *)dst, dstlen, (SOCKADDR_STORAGE *)1, (int)pkt, msglen + 5);
    }
    free(pkt);
}

tftp * __cdecl cn_wait(conn *c, unsigned short expected_opcode)
{
    SOCKADDR_STORAGE from;
    int fromlen;
    int timeout;
    int result;
    tftp *pkt;
    int matched;
    const char *err;

    for (;;) {
        timeout = (int)pow(2.0, (double)c->retrans);
        fromlen = sizeof(from);

        result = udp_read(c->netfd, c->last_rcv, timeout, 
                          &from, &fromlen, 0);

        if (result <= 0) {
            if (GetLastError() == WSAECONNRESET) {
                cn_close(c);
                return NULL;
            }
            if (cn_retrans(c, 0) == 0) {
                if (c->logging != 0) {
                    NlsPutMsgA(2, 4);
                }
                err = "";
                cn_err_UTF8(c, 0, 0, err, (struct sockaddr *)&from);
                cn_close(c);
                return NULL;
            }
            continue;
        }

        if (c->intrace != 0) {
            logpkt((char *)&from, fromlen, (SOCKADDR_STORAGE *)0, (int)c->last_rcv, result);
        }

        pkt = (tftp *)c->last_rcv;
        cn_swab(pkt, SWAB_TO_HOST);
        c->rcv_len = result;

        if (result < 2) {
            if (c->logging != 0) {
                NlsPutMsgA(2, 0x15);
            }
            cn_close(c);
            return NULL;
        }

        matched = 0;
        if (fromlen == c->fhostlen && from.ss_family == c->fhost.ss_family) {
            if (from.ss_family == AF_INET) {
                matched = (memcmp(&((struct sockaddr_in *)&from)->sin_addr,
                                  &((struct sockaddr_in *)&c->fhost)->sin_addr,
                                  sizeof(struct in_addr)) == 0);
            } else if (from.ss_family == AF_INET6) {
                matched = (memcmp(&((struct sockaddr_in6 *)&from)->sin6_addr,
                                  &((struct sockaddr_in6 *)&c->fhost)->sin6_addr,
                                  sizeof(struct in6_addr)) == 0);
            }
        }

        if (!matched) {
            err = "Sorry, wasn't talking to you!";
            cn_err_UTF8(c, TFTP_ERROR, (int)strlen(err), err,
                        (struct sockaddr *)&from);
            continue;
        }

        if (c->synced == 0 &&
            ((pkt->fp_opcode == expected_opcode &&
              pkt->fp_blkno == c->block_num) ||
             (pkt->fp_opcode == TFTP_OACK && c->expecting_oack != 0) ||
             (pkt->fp_opcode == TFTP_ERROR))) {
            /* First valid response from peer — sync */
            if (from.ss_family == AF_INET) {
                ((struct sockaddr_in *)&c->fhost)->sin_port =
                    ((struct sockaddr_in *)&from)->sin_port;
            } else if (from.ss_family == AF_INET6) {
                ((struct sockaddr_in6 *)&c->fhost)->sin6_port =
                    ((struct sockaddr_in6 *)&from)->sin6_port;
            }
            c->synced = 1;
            c->timeout = c->base_timeout;
        } else {
            /* Port must match the port we established during sync */
            if (((struct sockaddr_in *)&from)->sin_port !=
                ((struct sockaddr_in *)&c->fhost)->sin_port) {
                err = "unexpected port number";
                cn_err_UTF8(c, TFTP_ERROR, (int)strlen(err), err,
                            (struct sockaddr *)&from);
                continue;
            }
        }

        /* Process packet by opcode */
        if (pkt->fp_opcode == expected_opcode) {
            c->expecting_oack = 0;

            if (pkt->fp_blkno == c->block_num) {
                return pkt;
            }

            if (pkt->fp_blkno == (unsigned short)(c->block_num - 1) &&
                expected_opcode == TFTP_DATA) {
                /* Duplicate data; retransmit our ACK */
                if (cn_retrans(c, 1) == 0) {
                    cn_close(c);
                    return NULL;
                }
                continue;
            }

            if (pkt->fp_blkno > c->block_num) {
                if (c->logging != 0) {
                    NlsPutMsgA(2, 0x18);
                }
                cn_close(c);
                return NULL;
            }
        } else if (pkt->fp_opcode == TFTP_ERROR) {
            if (c->logging != 0) {
                NlsPutMsgA(2, 0x17);
            }
            cn_close(c);
            return NULL;
        } else if (pkt->fp_opcode == TFTP_OACK) {
            if (c->expecting_oack != 0) {
                if (!ProcessOack(c, pkt)) {
                    cn_close(c);
                    return NULL;
                }
                c->expecting_oack = 0;

                if (c->dir == 1) {
                    c->block_num = 0;
                    cn_ack(c);
                }
            }
            continue;
        } else {
            if (c->logging != 0) {
                NlsPutMsgA(2, 0x16);
            }
            cn_close(c);
            return NULL;
        }
    }
}

tftp * __cdecl cn_rcv(conn *c)
{
    tftp *pkt;

    pkt = cn_wait(c, TFTP_DATA);
    if (pkt != NULL) {
        c->cur_pkt = c->last_rcv;
        c->cur_len = c->rcv_len;
        cn_ack(c);
    }
    return pkt;
}

int __cdecl cn_retrans(conn *c, int force)
{
    SYSTEMTIME st;
    GetLocalTime(&st);

    NumRetrans++;

    if (force == 1 || (c->retrans++, c->retrans < 8)) {
        c->timeout <<= 1;
        if (c->timeout > 30) {
            c->timeout = 30;
        }
        cn_send(c, c->last_sent, c->last_len);
        return 1;
    }

    return 0;
}

int __cdecl cn_wrt(conn *c)
{
    tftp *pkt;
    char *payload;
    int payload_len;

    pkt = (tftp *)c->cur_pkt;
    pkt->fp_opcode = TFTP_DATA;
    pkt->fp_blkno = (unsigned short)(c->block_num + 1);
    cn_swab(pkt, SWAB_TO_NET);

    if (c->block_num != 0) {
        if (cn_wait(c, TFTP_ACK) == NULL) {
            return 0;
        }
    }

    c->block_num++;
    c->retrans = 0;

    payload = c->last_sent;
    payload_len = c->last_len;
    cn_send(c, payload, payload_len);

    c->cur_pkt = c->last_sent;
    return 1;
}

int __cdecl ProcessOack(conn *c, tftp *pkt)
{
    char *p;
    char *value;
    char *next;
    int blksize;

    p = (char *)(pkt + 2);
    p[c->rcv_len - 2] = '\0';

    while (*p != '\0') {
        if (_stricmp(p, "blksize") == 0) {
            value = p + 8;
            blksize = atoi(value);
            if (blksize < 8 || blksize > c->our_blksize) {
                cn_err_UTF8(c, 8, 0x40115c, "Invalid blksize",
                            (struct sockaddr *)&c->fhost);
                return 0;
            }
            c->blksize = blksize;
            next = value;
            while (*next != '\0') next++;
            p = next + 1;
        } else if (_stricmp(p, "timeout") == 0) {
            value = p + 8;
            next = value;
            while (*next != '\0') next++;
            p = next + 1;
        } else if (_stricmp(p, "tsize") == 0) {
            value = p + 6;
            next = value;
            while (*next != '\0') next++;
            p = next + 1;
        } else {
            while (*p != '\0') p++;
            p++;
            if (*p == '\0') {
                return 1;
            }
            while (*p != '\0') p++;
            p++;
        }
    }

    return 1;
}

conn * __cdecl cn_rq_UTF8(int fhostlen, const char *filename, int mode,
                          const char *mode_str, int blksize, int timeout,
                          int tsize, const struct sockaddr *fhost)
{
    conn *c;
    char *pkt;
    char *p;
    int remaining;
    int pkt_len;
    int option_count;

    /* Build a probe packet to estimate size */
    int needed = (int)strlen(filename) + (int)strlen(mode_str) + 32;
    if (needed >= MAX_PKT_SIZE) {
        return NULL;
    }

    c = (conn *)malloc(sizeof(conn));
    if (c == NULL) {
        NlsPutMsgA(2, 0xe);
        return NULL;
    }
    memset(c, 0, sizeof(conn));

    c->type = TFTP_RRQ;
    c->synced = 0;
    c->logging = 1;
    c->file = strsave(filename);
    c->mode = mode;
    c->c_mode = strsave(mode_str);

    if (fhost != NULL && fhostlen > 0 && fhostlen <= (int)sizeof(SOCKADDR_STORAGE)) {
        memcpy(&c->fhost, fhost, (size_t)fhostlen);
    }
    c->fhostlen = fhostlen;
    c->lport = 0;

    c->netfd = udp_open(0, &c->lport);
    if (c->netfd == (unsigned int)-1) {
        if (c->logging != 0) {
            NlsPutMsgA(2, 0x13);
        }
        free(c);
        return NULL;
    }

    c->last_sent = (char *)malloc(MAX_PKT_SIZE);
    if (c->last_sent == NULL) {
        if (c->logging != 0) {
            NlsPutMsgA(2, 0x10);
        }
        cn_close(c);
        return NULL;
    }

    pkt = c->last_sent;
    p = pkt;

    *(unsigned short *)p = (unsigned short)c->type;
    p += 2;

    strcpy_s(p, MAX_PKT_SIZE - (size_t)(p - pkt), filename);
    p += strlen(filename) + 1;

    strcpy_s(p, MAX_PKT_SIZE - (size_t)(p - pkt), mode_str);
    p += strlen(mode_str) + 1;

    c->our_blksize = 512;
    c->blksize = 512;
    c->expecting_oack = 0;
    c->base_timeout = 1;
    c->timeout = 1;

    option_count = 0;

    if (blksize != -1) {
        char tmp[16];
        if (blksize > 0x598) {
            blksize = 0x598;
        }
        _itoa_s(blksize, tmp, sizeof(tmp), 10);

        remaining = MAX_PKT_SIZE - (int)(p - pkt);
        strcpy_s(p, (size_t)remaining, "blksize");
        p += 8;
        remaining = MAX_PKT_SIZE - (int)(p - pkt);
        strcpy_s(p, (size_t)remaining, tmp);
        p += strlen(tmp) + 1;

        c->our_blksize = blksize;
        c->expecting_oack = 1;
        option_count++;
    }

    if (timeout != -1) {
        char tmp[16];
        _itoa_s(timeout, tmp, sizeof(tmp), 10);

        remaining = MAX_PKT_SIZE - (int)(p - pkt);
        strcpy_s(p, (size_t)remaining, "timeout");
        p += 8;
        remaining = MAX_PKT_SIZE - (int)(p - pkt);
        strcpy_s(p, (size_t)remaining, tmp);
        p += strlen(tmp) + 1;

        c->base_timeout = timeout;
        c->timeout = timeout;
        c->expecting_oack = 1;
        option_count++;
    }

    if (tsize != -1) {
        remaining = MAX_PKT_SIZE - (int)(p - pkt);
        strcpy_s(p, (size_t)remaining, "tsize");
        p += 6;
        remaining = MAX_PKT_SIZE - (int)(p - pkt);
        strcpy_s(p, (size_t)remaining, "0");
        p += 2;

        c->expecting_oack = 1;
        option_count++;
    }

    (void)option_count;
    pkt_len = (int)(p - pkt);

    cn_swab((tftp *)pkt, SWAB_TO_NET);
    cn_send(c, pkt, pkt_len);

    c->block_num = 1;
    c->retrans = 0;

    c->cur_pkt = (char *)malloc(MAX_PKT_SIZE);
    if (c->cur_pkt == NULL) {
        cn_close(c);
        return NULL;
    }

    c->last_rcv = (char *)malloc(MAX_PKT_SIZE);
    if (c->last_rcv == NULL) {
        cn_close(c);
        return NULL;
    }

    return c;
}

conn * __cdecl cn_rq(int fhostlen, const wchar_t *filename,
                     int mode, const wchar_t *mode_str,
                     int blksize, int timeout, int tsize,
                     const struct sockaddr *fhost)
{
    int needed;
    char *filename_utf8;
    conn *result;

    needed = WideCharToMultiByte(CP_UTF8, 0, filename, -1, NULL, 0, NULL, NULL);
    if (needed == 0) {
        NlsPutMsgA(2, 0x1b);
        return NULL;
    }

    filename_utf8 = (char *)malloc((size_t)needed);
    if (filename_utf8 == NULL) {
        NlsPutMsgA(2, 0x1b);
        return NULL;
    }

    WideCharToMultiByte(CP_UTF8, 0, filename, -1, filename_utf8, needed, NULL, NULL);
    result = cn_rq_UTF8(fhostlen, filename_utf8, mode, (const char *)mode_str,
                        blksize, timeout, tsize, fhost);
    free(filename_utf8);

    return result;
}

