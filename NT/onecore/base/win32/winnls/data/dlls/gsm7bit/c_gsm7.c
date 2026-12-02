//
// c_gsm7.c - GSM 7-bit Code Page Translation
//
// Reconstructed source from decompiled output.
//

#include <windows.h>
#include <winternl.h>
#include <strsafe.h>
#include <string.h>
#include <stddef.h>
#include <winnls.h>

typedef unsigned char  uchar;
typedef unsigned long  ulong;

// ============================================================================
// External ntdll imports (heap management)
// ============================================================================
NTSYSAPI PVOID   NTAPI RtlAllocateHeap(HANDLE HeapHandle, ULONG Flags, SIZE_T Size);
NTSYSAPI BOOLEAN NTAPI RtlFreeHeap(HANDLE HeapHandle, ULONG Flags, PVOID BaseAddress);

// ============================================================================
// Data tables
// ============================================================================

// ---- 16-byte code page tables ----

static uchar Page20A[16] = {
    0xA0,0xA0,0xA0,0xA0,0xA0,0xA0,0xA0,0xA0,
    0xA0,0xA0,0xA0,0xA0,0xE5,0xA0,0xA0,0xA0
};

static uchar Page12G[16] = {
    'G','g','G','g','H','h','H','h','I','i','I','i','I','i','I','i'
};

static wchar_t Basic7BitWC[12] = {
    L'\n', L' ', L'^', L'{', L'}', L'\\', L'[', L'~', L']', L'|', 0x20AC, 0
};

static uchar Page13G[16] = {
    'I','i',0xA0,0xA0,'J','j','K','k',0xA0,'L','l','L','l','L','l','L'
};

static uchar Page10G[16] = {
    'A','a','A','a','A','a','C','c','C','c','C','c','C','c','D','d'
};

static uchar Page38G[16] = {
    0xA0,0xA0,0xA0,0xA0,0xA0,0xA0,'A',0xA0,
    'E','H','I',0xA0,'O',0xA0,'Y',0x15
};

static uchar Page15T[16] = {
    0xA0,0xA0,0xA0,0xA0,0xA0,0xA0,0xA0,0xA0,
    0xA0,0xA0,0xA0,0xA0,0xA0,0xA0,0xD3,0xF3
};

static uchar Page4G[16] = {
    0x00,0xA0,0xA0,'C','D',0xA0,'F','G',0xA0,0xA0,'J',0xA0,'L',0xA0,0xA0,0xA0
};

static uchar PageDG[16] = {
    'D',']','O','O','O','O','\\','*',0x0B,'U','U','U','^','Y','T',0x1E
};

static uchar PageB[16] = {
    0xA0,0xA0,0xA0,0xA0,0xA0,0xA0,0xA0,0xA0,
    0xA0,0xA0,0xA0,0xA0,0xA0,0xA0,0xA0,'`'
};

static uchar Page3[16] = {
    '0','1','2','3','4','5','6','7','8','9',':',';','<','=','>','?'
};

static uchar Page3BG[16] = {
    0xA0,'A','B',0x13,0x10,'E','Z','H',0x19,'I','K',0x14,'M','N',0x1A,'O'
};

static uchar Page15G[16] = {
    'O','o',0xA0,0xA0,'R','r','R','r','R','r','S','s','S','s','S','s'
};

static uchar Page3CG[16] = {
    0x16,'P',0x18,0x18,'T','Y',0x12,'X',0x17,0x15,'I','Y','O','Y',0x15,0xA0
};

static uchar PageCG[16] = {
    'A','A','A','A','[',0x0E,0x1C,0x09,'E',0x1F,'E','E','I','I','I','I'
};

static uchar PageCP[16] = {
    0xC1,0x8E,0xE1,0xDB,'[',0x0E,0x1C,0x09,0xA0,0x1F,0x9F,0xA0,0xA0,0xC9,0xA0,0xA0
};

static uchar Page7[16] = {
    'p','q','r','s','t','u','v','w','x','y','z',0xA8,0xC0,0xA9,0xBD,0xA0
};

static uchar PageET[16] = {
    0x7F,0xA0,0xA0,0xA0,'{',0x0F,0x1D,0xE3,0x04,0x05,0xA0,0xA0,0x07,0xA0,0xA0,0xA0
};

static uchar PageA[16] = {
    0xA0,'@',0xA0,0x01,'$',0x03,0xA0,'_',0xA0,0xA0,0xA0,0xA0,0xA0,0xA0,0xA0,0xA0
};

static uchar PortugueseMB[38] = {
    0x05,0x09,0x0A,0x0B,0x0C,0x0E,0x0F,0x12,0x13,0x14,0x15,0x16,0x17,0x18,0x19,0x1F,
    '(',')','/','<','=','>','@','A','I','O','U','[','\\','a','e','i',
    'o','u','{','|',0x7F,0xFF
};

static uchar Page17G[16] = {
    'U','u','U','u',0xA0,0xA0,0xA0,0xA0,'Y','Z','z','Z','z','Z','z',0xA0
};

static uchar Page6[16] = {
    0xA0,'a','b','c','d','e','f','g','h','i','j','k','l','m','n','o'
};

static uchar Page39G[16] = {
    'I','A','B',0x13,0x10,'E','Z','H',0x19,'I','K',0x14,'M','N',0x1A,'O'
};

static wchar_t PortugueseWC[38] = {
    L'\x00EA', L'\x00E7', L'\n', L'\x00D4', L'\x00F4', L'\x00C1', L'\x00E1', L'\x03A6',
    L'\x0393', L'^',   L'\x03A9', L'\x03A0', L'\x03A8', L'\x03A3', L'\x0398', L'\x00CA',
    L'{',    L'}',    L'\\', L'[',    L'~',    L']',    L'|',    L'\x00C0',
    L'\x00CD', L'\x00D3', L'\x00DA', L'\x00C3', L'\x00D5', L'\x00C2', 0x20AC, L'\x00ED',
    L'\x00F3', L'\x00FA', L'\x00E3', L'\x00F5', L'\x00E2', 0
};

static uchar PageFP[16] = {
    0xA0,'}',0x08,0xEF,0x8C,0xFC,'|',0xA0,0x0C,0x06,0xF5,0xA0,'~',0xA0,0xA0,0xA0
};

static uchar Page11T[16] = {
    0xA0,0xA0,0xA0,0xA0,0xA0,0xA0,0xA0,0xA0,
    0xA0,0xA0,0xA0,0xA0,0xA0,0xA0,0xC7,0xE7
};

static uchar PageF[16] = {
    0xA0,'}',0x08,0xA0,0xA0,0xA0,'|',0xA0,0x0C,0x06,0xA0,0xA0,'~',0xA0,0xA0,0xA0
};

static uchar Page2[16] = {
    ' ','!','"','#',0x02,'%','&','\'','(',')','*','+',',','-','.','/'
};

static uchar Page11G[16] = {
    'D','d','E','e','E','e','E','e','E','e','E','e','G','g','G','g'
};

static uchar PageFS[16] = {
    0xA0,'}',0x08,0xEF,0xA0,0xA0,'|',0xA0,0x0C,0x06,0xF5,0xA0,'~',0xA0,0xA0,0xA0
};

static uchar PageEP[16] = {
    0x7F,0x8F,0xFF,0xFB,'{',0x0F,0x1D,0x89,0x04,0x05,0x85,0xA0,0x07,0xE9,0xA0,0xA0
};

static uchar Page14G[16] = {
    'l','L','l','N','n','N','n','N','n',0xA0,0xA0,0xA0,'O','o','O','o'
};

static uchar Empty[16] = {
    0xA0,0xA0,0xA0,0xA0,0xA0,0xA0,0xA0,0xA0,
    0xA0,0xA0,0xA0,0xA0,0xA0,0xA0,0xA0,0xA0
};

static wchar_t SpanishWC[20] = {
    L'\x00E7', L'\n', L' ', L'^', L'{', L'}', L'\\', L'[', L'~', L']',
    L'|', L'\x00C1', L'\x00CD', L'\x00D3', L'\x00DA', L'\x00E1', 0x20AC,
    L'\x00ED', L'\x00F3', L'\x00FA'
};

static uchar Page39[16] = {
    0xA0,0xA0,0xA0,0x13,0x10,0xA0,0xA0,0xA0,0x19,0xA0,0xA0,0x14,0xA0,0xA0,0x1A,0xA0
};

static uchar Page5[16] = {
    'P','Q','R','S','T','U','V','W','X','Y','Z',0xBC,0xAF,0xBE,0x94,0x11
};

static wchar_t TurkishWC[18] = {
    L'\n', L' ', L'^', L'{', L'}', L'\\', L'[', L'~', L']', L'|',
    L'\x011E', L'\x0130', L'\x015E', L'\x00E7', 0x20AC,
    L'\x011F', L'\x0131', L'\x015F'
};

static uchar PageE[16] = {
    0x7F,0xA0,0xA0,0xA0,'{',0x0F,0x1D,0xA0,0x04,0x05,0xA0,0xA0,0x07,0xA0,0xA0,0xA0
};

static wchar_t MBToWCTableFroAllButGreek[128] = {
    L'@', L'\x00A3', L'$', L'\x00A5', L'\x00E8', L'\x00E9', L'\x00F9', L'\x00EC',
    L'\x00F2', L'\x00C7', L'\n', L'\x00D8', L'\x00F8', L'\r', L'\x00C5', L'\x00E5',
    L'\x0394', L'_', L'\x03A6', L'\x0393', L'\x039B', L'\x03A9', L'\x03A0', L'\x03A8',
    L'\x03A3', L'\x0398', L'\x039E', L' ', L'\x00C6', L'\x00E6', L'\x00DF', L'\x00C9',
    L' ', L'!', L'"', L'#', L'\x00A4', L'%', L'&', L'\'',
    L'(', L')', L'*', L'+', L',', L'-', L'.', L'/',
    L'0', L'1', L'2', L'3', L'4', L'5', L'6', L'7',
    L'8', L'9', L':', L';', L'<', L'=', L'>', L'?',
    L'\x00A1', L'A', L'B', L'C', L'D', L'E', L'F', L'G',
    L'H', L'I', L'J', L'K', L'L', L'M', L'N', L'O',
    L'P', L'Q', L'R', L'S', L'T', L'U', L'V', L'W',
    L'X', L'Y', L'Z', L'\x00C4', L'\x00D6', L'\x00D1', L'\x00DC', L'\x00A7',
    L'\x00BF', L'a', L'b', L'c', L'd', L'e', L'f', L'g',
    L'h', L'i', L'j', L'k', L'l', L'm', L'n', L'o',
    L'p', L'q', L'r', L's', L't', L'u', L'v', L'w',
    L'x', L'y', L'z', L'\x00E4', L'\x00F6', L'\x00F1', L'\x00FC', L'\x00E0'
};

static uchar Basic7BitMB[12] = {
    '\n', 0x1B, 0x14, '(', ')', '/', '<', '=', '>', '@', 'e', 0xFF
};

static uchar Page4[16] = {
    0x00,'A','B','C','D','E','F','G','H','I','J','K','L','M','N','O'
};

static uchar Page3AG[16] = {
    0x16,'P',0xA0,0x18,'T','Y',0x12,'X',0x17,0x15,'I','Y','A','E','H','I'
};

static uchar PageC[16] = {
    0xA0,0xA0,0xA0,0xA0,'[',0x0E,0x1C,0x09,0xA0,0x1F,0xA0,0xA0,0xA0,0xA0,0xA0,0xA0
};

static uchar Page13T[16] = {
    0xC9,0xE9,0xA0,0xA0,0xA0,0xA0,0xA0,0xA0,
    0xA0,0xA0,0xA0,0xA0,0xA0,0xA0,0xA0,0xA0
};

static wchar_t GreekMBToWCTable[128] = {
    L'@', L'\x00A3', L'$', L'\x00A5', L'\x00E8', L'\x00E9', L'\x00F9', L'\x00EC',
    L'\x00F2', L'\x00C7', L'\n', L'\x00D8', L'\x00F8', L'\r', L'\x00C5', L'\x00E5',
    L'\x0394', L'_', L'\x03A6', L'\x0393', L'\x039B', L'\x03A9', L'\x03A0', L'\x03A8',
    L'\x03A3', L'\x0398', L'\x039E', L' ', L'\x00C6', L'\x00E6', L'\x00DF', L'\x00C9',
    L' ', L'!', L'"', L'#', L'\x00A4', L'%', L'&', L'\'',
    L'(', L')', L'*', L'+', L',', L'-', L'.', L'/',
    L'0', L'1', L'2', L'3', L'4', L'5', L'6', L'7',
    L'8', L'9', L':', L';', L'<', L'=', L'>', L'?',
    L'\x00A1', L'\x0391', L'\x0392', L'C', L'D', L'\x0395', L'F', L'G',
    L'\x0397', L'\x0399', L'J', L'\x039A', L'L', L'\x039C', L'\x039D', L'\x039F',
    L'\x03A1', L'Q', L'R', L'S', L'\x03A4', L'U', L'V', L'W',
    L'\x03A7', L'\x03A5', L'\x0396', L'\x00C4', L'\x00D6', L'\x00D1', L'\x00DC', L'\x00A7',
    L'\x00BF', L'a', L'b', L'c', L'd', L'e', L'f', L'g',
    L'h', L'i', L'j', L'k', L'l', L'm', L'n', L'o',
    L'p', L'q', L'r', L's', L't', L'u', L'v', L'w',
    L'x', L'y', L'z', L'\x00E4', L'\x00F6', L'\x00F1', L'\x00FC', L'\x00E0'
};

static uchar PageCS[16] = {
    0xA0,0xC1,0xA0,0xA0,'[',0x0E,0x1C,0x09,0xA0,0x1F,0xA0,0xA0,0xA0,0xC9,0xA0,0xA0
};

static uchar PageEG[16] = {
    0x7F,'a','a','a','{',0x0F,0x1D,'c',0x04,0x05,'e','e',0x07,'i','i','i'
};

static uchar PageFG[16] = {
    'd','}',0x08,'o','o','o','|','o',0x0C,0x06,'u','u','~','y','t','y'
};

static uchar TurkishMB[19] = {
    '\n', 0x1B, 0x14, '(', ')', '/', '<', '=', '>', '@',
    'G', 'I', 'S', 'c', 'e', 'g', 'i', 's', 0xFF
};

static uchar Page3A[16] = {
    0x16,0xA0,0xA0,0x18,0xA0,0xA0,0x12,0xA0,0x17,0x15,0xA0,0xA0,0xA0,0xA0,0xA0,0xA0
};

static uchar Page16G[16] = {
    'S','s','T','t','T','t','T','t','U','u','U','u','U','u','U','u'
};

static uchar PageDP[16] = {
    0xA0,']',0xA0,0xCF,0x8B,0xDC,'\\',0xA0,0x0B,0xA0,0xD5,0xA0,'^',0xA0,0xA0,0x1E
};

static uchar PageDS[16] = {
    0xA0,']',0xA0,0xCF,0xA0,0xA0,'\\',0xA0,0x0B,0xA0,0xD5,0xA0,'^',0xA0,0xA0,0x1E
};

static uchar PageD[16] = {
    0xA0,']',0xA0,0xA0,0xA0,0xA0,'\\',0xA0,0x0B,0xA0,0xA0,0xA0,'^',0xA0,0xA0,0x1E
};

static uchar PageES[16] = {
    0x7F,0xE1,0xA0,0xA0,'{',0x0F,0x1D,0x89,0x04,0x05,0xA0,0xA0,0x07,0xE9,0xA0,0xA0
};

static uchar Page5G[16] = {
    0xA0,'Q','R','S',0xA0,'U','V','W',0xA0,0xA0,0xA0,0xBC,0xAF,0xBE,0x94,0x11
};

static uchar Page0[16] = {
    0xA0,0xA0,0xA0,0xA0,0xA0,0xA0,0xA0,0xA0,
    0xA0,0xA0,0x0A,0xA0,0xA0,0x0D,0xA0,0xA0
};

// ---- Page pointer tables (31 entries each) ----

static uchar *GreekPages[31] = {
    Page0,   Empty,   Page2,   Page3,   Page4G,  Page5G,  Page6,   Page7,
    Empty,   Empty,   PageA,   PageB,   PageCG,  PageDG,  PageEG,  PageFG,
    Page10G, Page11G, Page12G, Page13G, Page14G, Page15G, Page16G, Page17G,
    Page38G, Page39G, Page3AG, Page3BG, Page3CG, Page20A, Empty
};

static uchar *TurkishPages[31] = {
    Page0,   Empty,   Page2,   Page3,   Page4,   Page5,   Page6,   Page7,
    Empty,   Empty,   PageA,   PageB,   PageC,   PageD,   PageET,  PageF,
    Empty,   Page11T, Empty,   Page13T, Empty,   Page15T, Empty,   Empty,
    Empty,   Page39,  Page3A,  Empty,   Empty,   Page20A, Empty
};

static uchar *PortuguesePages[31] = {
    Page0,   Empty,   Page2,   Page3,   Page4,   Page5,   Page6,   Page7,
    Empty,   Empty,   PageA,   PageB,   PageCP,  PageDP,  PageEP,  PageFP,
    Empty,   Empty,   Empty,   Empty,   Empty,   Empty,   Empty,   Empty,
    Empty,   Page39,  Page3A,  Empty,   Empty,   Page20A, Empty
};

static uchar *SpanishPages[31] = {
    Page0,   Empty,   Page2,   Page3,   Page4,   Page5,   Page6,   Page7,
    Empty,   Empty,   PageA,   PageB,   PageCS,  PageDS,  PageES,  PageFS,
    Empty,   Empty,   Empty,   Empty,   Empty,   Empty,   Empty,   Empty,
    Empty,   Page39,  Page3A,  Empty,   Empty,   Page20A, Empty
};

static uchar *Basic7BitPages[31] = {
    Page0,   Empty,   Page2,   Page3,   Page4,   Page5,   Page6,   Page7,
    Empty,   Empty,   PageA,   PageB,   PageC,   PageD,   PageE,   PageF,
    Empty,   Empty,   Empty,   Empty,   Empty,   Empty,   Empty,   Empty,
    Empty,   Page39,  Page3A,  Empty,   Empty,   Page20A, Empty
};

static uchar SpanishMB[21] = {
	'\t', '\n', 0x1B, 0x14, '(', ')', '/', '<', '=', '>', '@', 'A', 'I', 'O', 'U', 'a', 'e', 'i', 'o', 'u', 0xFF
};

// ---- Dispatch tables ----

static uchar **UnicodePages[5] = {
    Basic7BitPages,
    SpanishPages,
    PortuguesePages,
    TurkishPages,
    GreekPages
};

static wchar_t *MBToWCTables[5] = {
    MBToWCTableFroAllButGreek,
    MBToWCTableFroAllButGreek,
    MBToWCTableFroAllButGreek,
    MBToWCTableFroAllButGreek,
    GreekMBToWCTable
};

static uchar *SecondMBTables[5] = {
    Basic7BitMB,
    SpanishMB,
    PortugueseMB,
    TurkishMB,
    Basic7BitMB
};

static wchar_t *SecondWCTables[5] = {
    Basic7BitWC,
    SpanishWC,
    PortugueseWC,
    TurkishWC,
    Basic7BitWC
};

// ============================================================================
// Helper: Unicode code point -> table page index
// ============================================================================

static unsigned int UnicodePageIndex(unsigned short wc)
{
    unsigned int page = wc >> 4;

    if (page == 0x3A || page < 0x3A) {
        if (page == 0x3A)
            return 0x1A;
        if (page > 0x17) {
            if (page == 0x38)
                return 0x18;
            if (page != 0x39)
                return 0x1E;
            return 0x19;
        }
        return page;
    }
    if (page == 0x3B)
        return 0x1B;
    if (page == 0x3C)
        return 0x1C;
    if (page == 0x20A)
        return 0x1D;
    return 0x1E;
}

// ============================================================================
// FindCharIn2ndTable
// ============================================================================

static wchar_t FindCharIn2ndTable(uchar codepage, uchar ch)
{
    uchar *mbTable = SecondMBTables[codepage];
    int i = 0;

    while (mbTable[i] != 0xFF) {
        if (mbTable[i] == ch)
            return SecondWCTables[codepage][i];
        i++;
    }
    return (wchar_t)0xFFFF;
}

// ============================================================================
// GetBytesToUnicodeCount
// ============================================================================

static ulong GetBytesToUnicodeCount(uchar codepage, const char *src, int length, int strict)
{
    BOOL escape = FALSE;
    ulong count = 0;
    int i = 0;

    if (length > 0) {
        do {
            if (src[i] < 0) {
                if (strict) {
                    SetLastError(0x459);  // ERROR_NO_UNICODE_TRANSLATION
                    return FALSE;
                }
                if (escape) {
                    count++;
                    escape = FALSE;
                }
                count++;
            }
            else if (escape) {
                wchar_t wc = FindCharIn2ndTable(codepage, (uchar)src[i]);
                if (wc == (wchar_t)0xFFFF && strict) {
                    SetLastError(0x459);
                    return FALSE;
                }
                count++;
                escape = FALSE;
            }
            else {
                if (src[i] != 0x1B) {
                    count++;
                }
                else {
                    escape = TRUE;
                }
            }
            i++;
        } while (i < length);
    }
    return count;
}

// ============================================================================
// GetUnicodeToBytesCount
// ============================================================================

static ulong GetUnicodeToBytesCount(uchar codepage, const wchar_t *src, int length, int strict)
{
    ulong count = 0;
    unsigned int i = 0;

    if (length != 0) {
        do {
            unsigned short wc = src[i];
            unsigned int page = UnicodePageIndex(wc);
            uchar b = UnicodePages[codepage][page][wc & 0xF];

            if (b == 0xA0) {
                if (strict) {
                    SetLastError(0x459);
                    return FALSE;
                }
                b = ' ';
            }
            if ((char)b < 0)
                count++;
            count++;
            i++;
        } while (i < (unsigned int)length);
    }
    return count;
}

// ============================================================================
// MBToWC
// ============================================================================

static ulong MBToWC(uchar codepage, int strict, const char *src, int length,
                    wchar_t *dst, int dstSize)
{
    BOOL escape = FALSE;
    ulong count = 0;
    int i;
    wchar_t *buffer;
    HANDLE hHeap;

    if (dst == NULL || dstSize == 0) {
        return GetBytesToUnicodeCount(codepage, src, length, strict);
    }

    hHeap = GetProcessHeap();
    buffer = (wchar_t *)RtlAllocateHeap(hHeap, HEAP_ZERO_MEMORY, length * 2);
    if (buffer == NULL) {
        SetLastError(0x0E);  // ERROR_OUTOFMEMORY
        return FALSE;
    }

    i = 0;
    if (length > 0) {
        do {
            uchar byte = (uchar)src[i];

            if ((char)byte < 0) {
                if (strict) {
                    SetLastError(0x459);
                    RtlFreeHeap(hHeap, 0, buffer);
                    return FALSE;
                }
                if (escape) {
                    buffer[count++] = L' ';
                    escape = FALSE;
                }
                buffer[count++] = L' ';
            }
            else if (escape) {
                wchar_t wc = FindCharIn2ndTable(codepage, byte);
                if (wc == (wchar_t)0xFFFF) {
                    if (strict) {
                        SetLastError(0x459);
                        RtlFreeHeap(hHeap, 0, buffer);
                        return FALSE;
                    }
                    wc = L' ';
                }
                buffer[count++] = wc;
                escape = FALSE;
            }
            else {
                if (byte != 0x1B) {
                    buffer[count++] = MBToWCTables[codepage][byte];
                }
                else {
                    escape = TRUE;
                }
            }
            i++;
        } while (i < length);
    }

    if (dstSize < (int)count) {
        SetLastError(0x7A);  // ERROR_INSUFFICIENT_BUFFER
        RtlFreeHeap(hHeap, 0, buffer);
        return FALSE;
    }

    memcpy(dst, buffer, count * sizeof(wchar_t));
    RtlFreeHeap(hHeap, 0, buffer);
    return count;
}

// ============================================================================
// WCToMB
// ============================================================================

static ulong WCToMB(uchar codepage, int strict, const wchar_t *src, int length,
                    char *dst, int dstSize)
{
    ulong count = 0;
    unsigned int i;
    uchar *buffer;
    uchar **pages;
    HANDLE hHeap;

    if (dst == NULL || dstSize == 0) {
        return GetUnicodeToBytesCount(codepage, src, length, strict);
    }

    hHeap = GetProcessHeap();
    buffer = (uchar *)RtlAllocateHeap(hHeap, HEAP_ZERO_MEMORY, length * 2);
    pages = UnicodePages[codepage];

    i = 0;
    if (length != 0) {
        do {
            unsigned short wc = src[i];
            unsigned int page = UnicodePageIndex(wc);
            uchar b = pages[page][wc & 0xF];

            if (b == 0xA0) {
                if (strict) {
                    SetLastError(0x459);
                    RtlFreeHeap(hHeap, 0, buffer);
                    return FALSE;
                }
                b = ' ';
            }
            if ((char)b < 0) {
                buffer[count++] = 0x1B;
                b &= 0x7F;
            }
            buffer[count++] = b;
            i++;
        } while (i < (unsigned int)length);

        if (dstSize < (int)count) {
            SetLastError(0x7A);
            RtlFreeHeap(hHeap, 0, buffer);
            return FALSE;
        }
    }

    memcpy(dst, buffer, count);
    RtlFreeHeap(hHeap, 0, buffer);
    return count;
}

// ============================================================================
// NlsDllCodePageTranslation (exported entry point)
// ============================================================================

ulong __cdecl NlsDllCodePageTranslation(
    ulong codepage,
    ulong flags,
    char *mbstr,
    int mblen,
    wchar_t *wcstr,
    int wclen,
    LPCPINFO cpinfo)
{
    unsigned int op;
    int length;

    if (codepage - 55000 < 5) {
        op = (unsigned int)(flags & 0xF0000000);

        if (op == 0x10000000) {
            if (cpinfo != NULL) {
                cpinfo->MaxCharSize = 0;
                cpinfo->DefaultChar[0] = '\0';
                cpinfo->DefaultChar[1] = '\0';
                cpinfo->LeadByte[0] = '\0';
                cpinfo->LeadByte[1] = '\0';
                cpinfo->LeadByte[2] = '\0';
                cpinfo->LeadByte[3] = '\0';
                cpinfo->LeadByte[4] = '\0';
                cpinfo->LeadByte[5] = '\0';
                cpinfo->LeadByte[6] = '\0';
                cpinfo->LeadByte[7] = '\0';
                cpinfo->LeadByte[8] = '\0';
                cpinfo->LeadByte[9] = '\0';
                *(DWORD *)(cpinfo->LeadByte + 10) = 0;
                cpinfo->MaxCharSize = 2;
                cpinfo->DefaultChar[0] = ' ';
                return 1;
            }
        }
        else if (op == 0x40000000) {
            if ((flags & 0xBFFFFFF7) == 0) {
                length = mblen;
                if (mblen == -1) {
                    size_t len;
                    HRESULT hr = StringCchLengthA(mbstr, 0x7FFFFFFF, &len);
                    if (FAILED(hr))
                        goto invalid_param;
                    length = (int)len + 1;
                }
                return MBToWC((uchar)(codepage - 55000),
                              (flags & 0x8) != 0,
                              mbstr, length, wcstr, wclen);
            }
        }
        else if (op == 0x80000000) {
            if ((flags & 0x7FFFFF7F) == 0) {
                length = wclen;
                if (wclen == -1) {
                    size_t len;
                    HRESULT hr = StringCchLengthW(wcstr, 0x7FFFFFFF, &len);
                    if (FAILED(hr))
                        goto invalid_param;
                    length = (int)len + 1;
                }
                return WCToMB((uchar)(codepage - 55000),
                              (flags & 0x80) != 0,
                              wcstr, length, mbstr, mblen);
            }
        }
    }

invalid_param:
    SetLastError(87);  // ERROR_INVALID_PARAMETER
    return FALSE;
}

