#include <windows.h>

void __cdecl blkfree(wchar_t **param_1)

{
  int iVar1;
  int *in_ECX = 0;
  
  iVar1 = *in_ECX;
  while (iVar1 != 0) {
    LocalFree((wchar_t**)iVar1);
    in_ECX = in_ECX + 1;
    iVar1 = *in_ECX;
  }
  LocalFree(NULL);
  return;
}
