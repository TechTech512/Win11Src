#include <windows.h>
#include <winsock2.h>
#include <ws2tcpip.h>

#define MAX_PKT_SIZE 0x59e

#define TFTP_RRQ   1
#define TFTP_WRQ   2
#define TFTP_DATA  3
#define TFTP_ACK   4
#define TFTP_ERROR 5
#define TFTP_OACK  6

#define SWAB_TO_HOST 0
#define SWAB_TO_NET  1

typedef struct {
	unsigned short fp_opcode;
	unsigned short fp_blkno;
	char fp_blk[1432];
	char dummy;
} tftp;

typedef struct {
	unsigned int netfd;
	int type;
	int synced;
	unsigned short block_num;
	char *last_sent;
	int last_len;
	long nxt_retrans;
	int retrans;
	int timeout;
	char *cur_pkt;
	int cur_len;
	char *last_rcv;
	int rcv_len;
	char *file;
	int dir;
	int mode;
	char *c_mode;
	SOCKADDR_STORAGE fhost;
	int fhostlen;
	int lport;
	int intrace;
	int outtrace;
	int logging;
	int our_blksize;
	int blksize;
	int base_timeout;
	int expecting_oack;
} conn, *pconn;

