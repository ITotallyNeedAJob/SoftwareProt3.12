#include "s25_common.hpp"
void update_edit_actions_929390(Window* self,u32 a,u32 b){
if(FIELD8(self,0xC38)==0)return;
u32 focus=s25_vcall_E8(self,0x85C,0,0);
bool noFocus=(focus==0);
s25_7C3650(FIELD32(self,0xC3C));
bool undo=false;
if(noFocus)undo=s25_10EB9B0(FIELD32(self,0xC2C)+0x10)!=0;
s25_set_action(self,S25_STR_UNDO,0xA,undo);
bool redo=false;
if(noFocus)redo=s25_10EB9A0(FIELD32(self,0xC2C)+0x10)!=0;
s25_set_action(self,S25_STR_REDO,0xB,redo);
s25_set_action(self,S25_STR_SEPARATOR,0,1);
bool cut=!noFocus&&s25_10CCC80(FIELD32(self,0xB9C))==0;
s25_set_action(self,S25_STR_CUT,0xC,cut);
bool copy=s25_10CCC80(FIELD32(self,0xB9C))==0;
s25_set_action(self,S25_STR_COPY,0xD,copy);
bool paste=noFocus&&s25_vcall_E8(self,0x87D,0,0)!=0;
s25_set_action(self,S25_STR_PASTE,0xE,paste);
bool del=noFocus&&s25_10CCC80(FIELD32(self,0xB9C))==0;
s25_set_action(self,S25_STR_DELETE,0xF,del);
s25_set_action(self,S25_STR_SEPARATOR,0,1);
s25_set_action(self,S25_STR_SELECT_ALL,0x10,1);
s25_7C5CE0(FIELD32(self,0xC3C),a,b,(u32)(std::uintptr_t)self+4);
}
