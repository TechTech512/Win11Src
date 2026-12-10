#pragma warning (disable:4716)
#include <usp10.h>

void LpkPresent(void){}

_Check_return_ HRESULT WINAPI ScriptApplyDigitSubstitution(
    _In_reads_(1) const SCRIPT_DIGITSUBSTITUTE *psds,  // In   Digit substitution settings
    _Out_writes_(1) SCRIPT_CONTROL              *psc,   // Out  Script control structure
    _Out_writes_(1) SCRIPT_STATE                *pss){}  // Out  Script state structure

_Check_return_ HRESULT WINAPI ScriptApplyLogicalWidth(
    _In_reads_(cChars) const int               *piDx,          // In     Logical dx array to apply
    int                                         cChars,         // In     Count of logical codepoints in run
    int                                         cGlyphs,        // In     Glyph count
    _In_reads_(cChars) const WORD              *pwLogClust,    // In     Logical clusters
    _In_reads_(cGlyphs) const SCRIPT_VISATTR   *psva,          // In     Visual attributes from ScriptShape/Place
    _In_reads_(cGlyphs) const int              *piAdvance,     // In     Glyph advance widths from ScriptPlace
    _In_reads_(1) const SCRIPT_ANALYSIS        *psa,           // In     Script analysis from item attributes
    _Inout_updates_opt_(1) ABC                   *pABC,          // InOut  Updated item ABC width (optional)
    _Out_writes_all_(cGlyphs) int              *piJustify){}    // Out    Resulting glyph advance widths for ScriptTextOut

_Check_return_ HRESULT WINAPI ScriptBreak(
    _In_reads_(cChars) const WCHAR             *pwcChars,  // In   Logical unicode item
    int                                         cChars,     // In   Length of unicode item
    _In_reads_(1) const SCRIPT_ANALYSIS        *psa,       // In   Result of earlier ScriptItemize call
    _Out_writes_all_(cChars) SCRIPT_LOGATTR    *psla){}     // Out  Logical character attributes

_Check_return_ HRESULT WINAPI ScriptCPtoX(
    int                                         iCP,            // In   Logical character position in run
    BOOL                                        fTrailing,      // In   Which edge (default - leading)
    int                                         cChars,         // In   Count of logical codepoints in run
    int                                         cGlyphs,        // In   Count of glyphs in run
    _In_reads_(cChars) const WORD              *pwLogClust,    // In   Logical clusters
    _In_reads_(cGlyphs) const SCRIPT_VISATTR   *psva,          // In   Visual glyph attributes array
    _In_reads_(cGlyphs) const int              *piAdvance,     // In   Advance widths
    _In_reads_(1) const SCRIPT_ANALYSIS        *psa,           // In   Script analysis from item attributes
    int                                         *piX){}          // Out  Resulting X position

_Check_return_ HRESULT WINAPI ScriptCacheGetHeight(
    HDC                                     hdc,        // In    Optional (see notes on caching)
    _Inout_updates_(1) SCRIPT_CACHE        *psc,       // InOut Address of Cache handle
    _Out_writes_(1) long                    *tmHeight){} // Out   Receives font height in pixels

_Check_return_ HRESULT WINAPI ScriptFreeCache(
    _Inout_updates_(1) _At_(*psc, _Post_null_) SCRIPT_CACHE   *psc){}       //InOut  Cache handle

_Check_return_ HRESULT WINAPI ScriptGetCMap(
    HDC                                     hdc,            // In    Optional (see notes on caching)
    _Inout_updates_(1) SCRIPT_CACHE        *psc,           // InOut Address of Cache handle
    _In_reads_(cChars) const WCHAR         *pwcInChars,    // In    Unicode codepoint(s) to look up
    int                                     cChars,         // In    Number of characters
    DWORD                                   dwFlags,        // In    Flags such as SGCM_RTL
    _Out_writes_(cChars) WORD               *pwOutGlyphs){}  // Out   Array of glyphs, one per input character

_Check_return_ HRESULT WINAPI ScriptGetFontAlternateGlyphs(
    _In_opt_           HDC                    hdc,             // In    Optional (see under caching)
    _Inout_            SCRIPT_CACHE          *psc,             // InOut Cache handle
    _In_opt_           SCRIPT_ANALYSIS       *psa,             // In    Result of ScriptItemize  (can be NULL)
    _In_               OPENTYPE_TAG           tagScript,       // In    Font script tag
    _In_               OPENTYPE_TAG           tagLangSys,      // In    Font language system tag for shaping
    _In_               OPENTYPE_TAG           tagFeature,      // In    Feature tag to test for alternates
    
    _In_               WORD                   wGlyphId,        // In    Original glyph
    
    _In_               int                    cMaxAlternates,  // In    Length of pAlternateGlyphs tags array
    _Out_writes_to_(cMaxAlternates, *pcAlternates) WORD *pAlternateGlyphs, // Out:  list of feature tags in the font
    _Out_              int                   *pcAlternates     // Out:  Number of alternates returned
){}

_Check_return_ HRESULT WINAPI ScriptGetFontFeatureTags(
    _In_opt_           HDC                    hdc,             // In    Optional (see under caching)
    _Inout_            SCRIPT_CACHE          *psc,             // InOut Cache handle
    _In_opt_           SCRIPT_ANALYSIS       *psa,             // In    Result of ScriptItemize  (can be NULL)
    _In_               OPENTYPE_TAG           tagScript,       // In    Font script tag
    _In_               OPENTYPE_TAG           tagLangSys,      // In    Font language system tag for shaping
    
    _In_               int                    cMaxTags,        // In    Length of pLangsys tags array
    _Out_writes_to_(cMaxTags, *pcTags) OPENTYPE_TAG *pFeatureTags,   // Out:  list of feature tags in the font
    _Out_              int                   *pcTags           // Out:  Number of tags returned
){}

_Check_return_ HRESULT WINAPI ScriptGetFontLanguageTags(
    _In_opt_           HDC                    hdc,             // In    Optional (see under caching)
    _Inout_            SCRIPT_CACHE          *psc,             // InOut Cache handle
    _In_opt_           SCRIPT_ANALYSIS       *psa,             // In    Result of ScriptItemize  (can be NULL)
    _In_               OPENTYPE_TAG           tagScript,       // In    Font script tag
    
    _In_               int                    cMaxTags,        // In    Length of pLangsys tags array
    _Out_writes_to_(cMaxTags, *pcTags) OPENTYPE_TAG *pLangsysTags,    // Out:  list of Langsys tags in the font
    _Out_              int                   *pcTags           // Out:  Number of tags returned
){}

_Check_return_ HRESULT WINAPI ScriptGetFontProperties(
    HDC                                     hdc,    // In    Optional (see notes on caching)
    _Inout_updates_(1) SCRIPT_CACHE        *psc,   // InOut Address of Cache handle
    _Out_writes_(1) SCRIPT_FONTPROPERTIES   *sfp){}  // Out   Receives properties for this font

_Check_return_ HRESULT WINAPI ScriptGetFontScriptTags(
    _In_opt_           HDC                              hdc,             // In    Optional (see under caching)
    _Inout_            SCRIPT_CACHE                    *psc,             // InOut Cache handle
    _In_opt_           SCRIPT_ANALYSIS                 *psa,             // In    Result of ScriptItemize (can be NULL)
    _In_               int                              cMaxTags,        // In    Length of pScriptTags array
    _Out_writes_to_(cMaxTags, *pcTags) OPENTYPE_TAG  *pScriptTags,     // Out:  list of script tags in the font
    _Out_              int                             *pcTags           // Out:  Number of tags returned
){}

_Check_return_ HRESULT WINAPI ScriptGetGlyphABCWidth(
    HDC                                     hdc,        // In    Optional (see notes on caching)
    _Inout_updates_(1) SCRIPT_CACHE        *psc,       // InOut Address of Cache handle
    WORD                                    wGlyph,     // In    Glyph
    _Out_writes_(1) ABC                     *pABC){}     // Out   ABC width

_Check_return_ HRESULT WINAPI ScriptGetLogicalWidths(
    _In_reads_(1) const SCRIPT_ANALYSIS        *psa,           // In   Script analysis from item attributes
    int                                         cChars,         // In   Count of logical codepoints in run
    int                                         cGlyphs,        // In   Count of glyphs in run
    _In_reads_(cGlyphs) const int              *piGlyphWidth,  // In   Advance widths
    _In_reads_(cChars) const WORD              *pwLogClust,    // In   Logical clusters
    _In_reads_(cGlyphs) const SCRIPT_VISATTR   *psva,          // In   Visual glyph attributes
    _In_reads_(cChars) int                     *piDx){}         // Out  Logical widths

_Check_return_ HRESULT WINAPI ScriptGetProperties(
    _Outptr_result_buffer_(*piNumScripts) const SCRIPT_PROPERTIES   ***ppSp,        // Out  Receives pointer to table of pointers to properties indexed by script
    _Out_ int                                                     *piNumScripts){} // Out  Receives number of scripts (valid values are 0 through NumScripts-1)

_Check_return_ HRESULT WINAPI ScriptIsComplex(
    _In_reads_(cInChars) const WCHAR   *pwcInChars,    //In  String to be tested
    int                                 cInChars,       //In  Length in characters
    DWORD                               dwFlags){}       //In  Flags (see above)

_Check_return_ HRESULT WINAPI ScriptItemize(
    _In_reads_(cInChars) const WCHAR                   *pwcInChars,    // In   Unicode string to be itemized
    int                                                 cInChars,       // In   Codepoint count to itemize
    int                                                 cMaxItems,      // In   Max length of itemization array
    _In_reads_opt_(1) const SCRIPT_CONTROL             *psControl,     // In   Analysis control (optional)
    _In_reads_opt_(1) const SCRIPT_STATE               *psState,       // In   Initial bidi algorithm state (optional)
    _Out_writes_to_(cMaxItems, *pcItems) SCRIPT_ITEM  *pItems,        // Out  Array to receive itemization
    _Out_writes_(1) int                                 *pcItems){}      // Out  Count of items processed (optional)

_Check_return_ HRESULT WINAPI ScriptItemizeOpenType(
    _In_reads_(cInChars) const WCHAR                   *pwcInChars,    // In   Unicode string to be itemized
    _In_                  int                            cInChars,      // In   Codepoint count to itemize
    _In_                  int                            cMaxItems,     // In   Max length of itemization array
    _In_opt_              const SCRIPT_CONTROL          *psControl,     // In   Analysis control (optional)
    _In_opt_              const SCRIPT_STATE            *psState,       // In   Initial bidi algorithm state (optional)
    _Out_writes_to_(cMaxItems, *pcItems) SCRIPT_ITEM  *pItems,        // Out  Array to receive itemization
    _Out_writes_to_(cMaxItems, *pcItems) OPENTYPE_TAG *pScriptTags,   // Out  Array of script tags - parallel to items
    _Out_                 int                           *pcItems){}      // Out  Count of items processed (optional)

_Check_return_ HRESULT WINAPI ScriptJustify(
    _In_reads_(cGlyphs) const SCRIPT_VISATTR   *psva,          // In   Collected visual attributes for entire line
    _In_reads_(cGlyphs) const int              *piAdvance,     // In   Advance widths from ScriptPlace
    int                                         cGlyphs,        // In   Size of all arrays
    int                                         iDx,            // In   Desired width change, either increase or descrease
    int                                         iMinKashida,    // In   Minimum length of continuous kashida glyph to generate
    _Out_writes_all_(cGlyphs) int              *piJustify){}    // Out  Updated advance widths to pass to ScriptTextOut

_Check_return_ HRESULT WINAPI ScriptLayout(
    int                             cRuns,                  // In   Number of runs to process
    _In_reads_(cRuns) const BYTE    *pbLevel,               // In   Array of run embedding levels
    _Out_writes_all_opt_(cRuns) int *piVisualToLogical,     // Out  List of run indices in visual order
    _Out_writes_all_opt_(cRuns) int *piLogicalToVisual){}    // Out  List of visual run positions

_Check_return_ HRESULT WINAPI ScriptPlace(
    HDC                                         hdc,        // In    Optional (see under caching)
    _Inout_updates_(1) SCRIPT_CACHE             *psc,       // InOut Cache handle
    _In_reads_(cGlyphs) const WORD              *pwGlyphs,  // In    Glyph buffer from prior ScriptShape call
    int                                         cGlyphs,    // In    Number of glyphs
    _In_reads_(cGlyphs) const SCRIPT_VISATTR    *psva,      // In    Visual glyph attributes
    _Inout_updates_(1) SCRIPT_ANALYSIS          *psa,       // InOut Result of ScriptItemize (may have fNoGlyphIndex set)
    _Out_writes_all_(cGlyphs) int               *piAdvance, // Out   Advance wdiths
    _Out_writes_all_opt_(cGlyphs) GOFFSET       *pGoffset,  // Out   x,y offset for combining glyph
    _Out_writes_(1) ABC                         *pABC){}     // Out   Composite ABC for the whole run (Optional)

_Check_return_ HRESULT WINAPI ScriptPlaceOpenType(
    _In_opt_                   HDC                     hdc,            // In    Optional (see under caching)
    _Inout_                    SCRIPT_CACHE           *psc,            // InOut Cache handle
    _Inout_                    SCRIPT_ANALYSIS        *psa,            // InOut Result of ScriptItemize (may have fNoGlyphIndex set)

    _In_                       OPENTYPE_TAG            tagScript,      // In    Font script tag for shaping
    _In_                       OPENTYPE_TAG            tagLangSys,     // In    Font language system tag for shaping
    _In_reads_opt_(cRanges)   int                     *rcRangeChars,      // In    Array of number of characters per range
    _In_reads_opt_(cRanges)   TEXTRANGE_PROPERTIES   **rpRangeProperties, // In    Array of range properties (for each range)
    _In_                       int                     cRanges,           // In    Number of ranges

    _In_reads_(cChars)        const WCHAR             *pwcChars,       // In    Logical unicode run
    _In_reads_(cChars)        WORD                    *pwLogClust,     // In    Logical clusters
    _In_reads_(cChars)        SCRIPT_CHARPROP         *pCharProps,     // In    Output buffer for character properties
    _In_                       int                     cChars,         // In    Length of unicode run
    
    _In_reads_(cGlyphs)       const WORD              *pwGlyphs,       // In    Glyph buffer from prior ScriptShape call
    _In_reads_(cGlyphs)       const SCRIPT_GLYPHPROP  *pGlyphProps,    // In    Glyph properties
    _In_                       int                     cGlyphs,        // In    Number of glyphs
    
    _Out_writes_all_(cGlyphs) int                     *piAdvance,      // Out   Advance widths
    _Out_writes_all_(cGlyphs) GOFFSET                 *pGoffset,       // Out   x,y offset for combining glyph
    _Out_opt_                  ABC                    *pABC){}          // Out   Composite ABC for the whole run (Optional)

_Check_return_ HRESULT WINAPI ScriptPositionSingleGlyph(
    _In_opt_           HDC                    hdc,             // In    Optional (see under caching)
    _Inout_            SCRIPT_CACHE          *psc,             // InOut Cache handle
    _In_opt_           SCRIPT_ANALYSIS       *psa,             // In    Result of ScriptItemize  (can be NULL)
    _In_               OPENTYPE_TAG           tagScript,       // In    Font script tag
    _In_               OPENTYPE_TAG           tagLangSys,      // In    Font language system tag for shaping
    _In_               OPENTYPE_TAG           tagFeature,      // In    Feature tag to test for alternates
    _In_               LONG                   lParameter,      // In    Feature parameter

    _In_               WORD                   wGlyphId,         // In    Glyph id to be moved
    _In_               int                    iAdvance,         // In    Original glyph advance width
    _In_               GOFFSET                GOffset,          // In    Original glyph offset
    
    _Out_              int                   *piOutAdvance,     // Out   Adjusted advance width
    _Out_              GOFFSET               *pOutGoffset       // Out   Adjusted offset
){}

_Check_return_ HRESULT WINAPI ScriptRecordDigitSubstitution(
    LCID                                    Locale,     // In   LOCALE_USER_DEFAULT or desired locale
    _Out_writes_(1) SCRIPT_DIGITSUBSTITUTE  *psds){}     // Out  Digit substitution settings

_Check_return_ HRESULT WINAPI ScriptShape(
    HDC                                                     hdc,            // In    Optional (see under caching)
    _Inout_updates_(1) SCRIPT_CACHE                         *psc,           // InOut Cache handle
    _In_reads_(cChars) const WCHAR                          *pwcChars,      // In    Logical unicode run
    int                                                     cChars,         // In    Length of unicode run
    int                                                     cMaxGlyphs,     // In    Max glyphs to generate
    _Inout_updates_(1) SCRIPT_ANALYSIS                      *psa,           // InOut Result of ScriptItemize (may have fNoGlyphIndex set)
    _Out_writes_to_(cMaxGlyphs, *pcGlyphs) WORD             *pwOutGlyphs,   // Out   Output glyph buffer
    _Out_writes_all_(cChars) WORD                           *pwLogClust,    // Out   Logical clusters
    _Out_writes_to_(cMaxGlyphs, *pcGlyphs) SCRIPT_VISATTR   *psva,          // Out   Visual glyph attributes
    _Out_writes_(1) int                                     *pcGlyphs){}     // Out   Count of glyphs generated

_Check_return_ HRESULT WINAPI ScriptShapeOpenType(
    _In_opt_                   HDC                     hdc,            // In    Optional (see under caching)
    _Inout_                    SCRIPT_CACHE           *psc,            // InOut Cache handle
    _Inout_                    SCRIPT_ANALYSIS        *psa,            // InOut Result of ScriptItemize (may have fNoGlyphIndex set)

    _In_                       OPENTYPE_TAG            tagScript,      // In    Font script tag for shaping
    _In_                       OPENTYPE_TAG            tagLangSys,     // In    Font language system tag for shaping
    _In_reads_opt_(cRanges)   int                     *rcRangeChars,      // In    Array of number of characters per range
    _In_reads_opt_(cRanges)   TEXTRANGE_PROPERTIES   **rpRangeProperties, // In    Array of range properties (for each range)
    _In_                       int                     cRanges,           // In    Number of ranges

    _In_reads_(cChars)        const WCHAR             *pwcChars,       // In    Logical unicode run
    _In_                       int                     cChars,         // In    Length of unicode run
    _In_                       int                     cMaxGlyphs,     // In    Max glyphs to generate

    _Out_writes_all_(cChars)  WORD                    *pwLogClust,     // Out   Logical clusters
    _Out_writes_all_(cChars)  SCRIPT_CHARPROP         *pCharProps,     // Out   Output buffer for character properties
    
    _Out_writes_to_(cMaxGlyphs, *pcGlyphs) WORD       *pwOutGlyphs,    // Out   Output glyph buffer
    _Out_writes_to_(cMaxGlyphs, *pcGlyphs) SCRIPT_GLYPHPROP       *pOutGlyphProps, // Out   Visual glyph attributes
    _Out_                                    int      *pcGlyphs){}      // Out   Count of glyphs generated

const int* WINAPI ScriptString_pcOutChars(
    _In_reads_(1) SCRIPT_STRING_ANALYSIS   ssa){} 

const SCRIPT_LOGATTR* WINAPI ScriptString_pLogAttr(
    _In_reads_(1) SCRIPT_STRING_ANALYSIS   ssa){} 

const SIZE* WINAPI ScriptString_pSize(
    _In_reads_(1) SCRIPT_STRING_ANALYSIS   ssa){} 

_Check_return_ HRESULT WINAPI ScriptStringAnalyse(
    HDC                                             hdc,        //In  Device context (required)
    const void                                      *pString,   //In  String in 8 or 16 bit characters
    int                                             cString,    //In  Length in characters (Must be at least 1)
    int                                             cGlyphs,    //In  Required glyph buffer size (default cString*1.5 + 16)
    int                                             iCharset,   //In  Charset if an ANSI string, -1 for a Unicode string
    DWORD                                           dwFlags,    //In  Analysis required
    int                                             iReqWidth,  //In  Required width for fit and/or clip
    _In_reads_opt_(1) SCRIPT_CONTROL               *psControl, //In  Analysis control (optional)
    _In_reads_opt_(1) SCRIPT_STATE                 *psState,   //In  Analysis initial state (optional)
    _In_reads_opt_(cString) const int              *piDx,      //In  Requested logical dx array
    _In_reads_opt_(1) SCRIPT_TABDEF                *pTabdef,   //In  Tab positions (optional)
    const BYTE                                      *pbInClass, //In  Legacy GetCharacterPlacement character classifications (deprecated)
    _Outptr_result_buffer_(1) SCRIPT_STRING_ANALYSIS    *pssa){}     //Out Analysis of string

_Check_return_ HRESULT WINAPI ScriptStringCPtoX(
    _In_reads_(1) SCRIPT_STRING_ANALYSIS   ssa,        //In  String analysis
    int                                     icp,        //In  Caret character position
    BOOL                                    fTrailing,  //In  Which edge of icp
    _Out_writes_(1) int                     *pX){}       //Out Corresponding x offset

_Check_return_ HRESULT WINAPI ScriptStringFree(
    _Inout_updates_(1) SCRIPT_STRING_ANALYSIS  *pssa){}  //InOut Address of pointer to analysis

_Check_return_ HRESULT WINAPI ScriptStringGetLogicalWidths(
    _In_reads_(1) SCRIPT_STRING_ANALYSIS   ssa,
    int                                     *piDx){}

_Check_return_ HRESULT WINAPI ScriptStringGetOrder(
    _In_reads_(1) SCRIPT_STRING_ANALYSIS   ssa,
    UINT                                    *puOrder){} 

_Check_return_ HRESULT WINAPI ScriptStringOut(
    _In_reads_(1) SCRIPT_STRING_ANALYSIS   ssa,            //In  Analysis with glyphs
    int                                     iX,             //In
    int                                     iY,             //In
    UINT                                    uOptions,       //In  ExtTextOut options
    _In_reads_opt_(1) const RECT           *prc,           //In  Clipping rectangle (iff ETO_CLIPPED)
    int                                     iMinSel,        //In  Logical selection. Set iMinSel>=iMaxSel for no selection
    int                                     iMaxSel,        //In
    BOOL                                    fDisabled){}     //In  If disabled, only the background is highlighted.

_Check_return_ HRESULT WINAPI ScriptStringValidate(
    _In_reads_(1) SCRIPT_STRING_ANALYSIS   ssa){} 

_Check_return_ HRESULT WINAPI ScriptStringXtoCP(
    _In_reads_(1) SCRIPT_STRING_ANALYSIS   ssa,            // In
    int                                     iX,             // In
    _Out_writes_(1) int                     *piCh,          // Out
    _Out_writes_(1) int                     *piTrailing){}   // Out

_Check_return_ HRESULT WINAPI ScriptSubstituteSingleGlyph(
    _In_opt_           HDC                    hdc,             // In    Optional (see under caching)
    _Inout_            SCRIPT_CACHE          *psc,             // InOut Cache handle
    _In_opt_           SCRIPT_ANALYSIS       *psa,             // In    Result of ScriptItemize  (can be NULL)
    _In_               OPENTYPE_TAG           tagScript,       // In    Font script tag
    _In_               OPENTYPE_TAG           tagLangSys,      // In    Font language system tag for shaping
    _In_               OPENTYPE_TAG           tagFeature,      // In    Feature tag to test for alternates
    _In_               LONG                   lParameter,      // In    Feature parameter

    _In_               WORD                   wGlyphId,         // In    Original glyph id
    _Out_              WORD                  *pwOutGlyphId      // Out   Substituted glyph id
){}

_Check_return_ HRESULT WINAPI ScriptTextOut(
    const HDC                               hdc,            // In     OS handle to device context (required)
    _Inout_updates_(1) SCRIPT_CACHE        *psc,           // InOut  Cache handle
    int                                     x,              // In     x,y position for first glyph
    int                                     y,              // In
    UINT                                    fuOptions,      // In     ExtTextOut options
    _In_reads_opt_(1) const RECT           *lprc,          // In     optional clipping/opaquing rectangle
    _In_reads_(1) const SCRIPT_ANALYSIS    *psa,           // In     Result of ScriptItemize
    _Reserved_ const WCHAR                  *pwcReserved,   // In     Reserved (requires NULL)
    _Reserved_ int                          iReserved,      // In     Reserved (requires 0)
    _In_reads_(cGlyphs) const WORD         *pwGlyphs,      // In     Glyph buffer from prior ScriptShape call
    int                                     cGlyphs,        // In     Number of glyphs
    _In_reads_(cGlyphs) const int          *piAdvance,     // In     Advance widths from ScriptPlace
    _In_reads_opt_(cGlyphs) const int      *piJustify,     // In     Justified advance widths (optional)
    _In_reads_(cGlyphs) const GOFFSET      *pGoffset){}     // In     x,y offset for combining glyph

_Check_return_ HRESULT WINAPI ScriptXtoCP(
    int                                         iX,             // In   X offset from left of run
    int                                         cChars,         // In   Count of logical codepoints in run
    int                                         cGlyphs,        // In   Count of glyphs in run
    _In_reads_(cChars) const WORD              *pwLogClust,    // In   Logical clusters
    _In_reads_(cGlyphs) const SCRIPT_VISATTR   *psva,          // In   Visual glyph attributes
    _In_reads_(cGlyphs) const int              *piAdvance,     // In   Advance widths
    _In_reads_(1) const SCRIPT_ANALYSIS        *psa,           // In   Script analysis from item attributes
    _Out_writes_(1) int                         *piCP,          // Out  Resulting character position
    _Out_writes_(1) int                         *piTrailing){}   // Out  Leading or trailing half flag

void UspAllocCache(void){}
void UspAllocTemp(void){}
void UspFreeMem(void){}
