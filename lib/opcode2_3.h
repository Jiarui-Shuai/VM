#ifndef OPCODE2_3_HDER
#define OPCODE2_3_HDER

#include "comp_basic.h"
/*
2 Write
 - 0x2(1hex)(4hex:ptr)(4hex:num)
3 Copy
 - 0x3(1hex)(1hex)(4hex)(4hex)
 - 0x3 00000 0 0 0000 0000
*/
void Opcode2(ull args){
	short ptr;
	if(getHexDigit(args, 8) == 1){
		ptr = memory[(args >> 16) & 0xFFFF];
	}else{
		ptr = (args >> 16) & 0xFFFF; 
	}
	memory[ptr] = args & 0xFFFF;
}

void Opcode3(ull args){
	short ptr1,ptr2;
	if(getHexDigit(args, 9) == 1){
		ptr1 = memory[(args >> 16) & 0xFFFF];
	}else{
		ptr1 = (args >> 16) & 0xFFFF; 
	}
	if(getHexDigit(args, 8) == 1){
		ptr2 = memory[args & 0xFFFF];
	}else{
		ptr2 = args & 0xFFFF; 
	}
	memory[ptr1] = memory[ptr2];
}

#endif
