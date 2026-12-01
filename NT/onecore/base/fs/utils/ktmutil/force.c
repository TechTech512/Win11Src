#include <windows.h>
#include "msg.h"

extern void __cdecl DisplayMsg(long param_1);

int __cdecl ForceHelp(int param_1,wchar_t **param_2)

{
  DisplayMsg(MY_MESSAGE_2712);
  return FALSE;
}
