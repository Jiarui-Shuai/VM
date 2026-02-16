#ifndef OPCODE5_HDER
#define OPCODE5_HDER

#include "comp_basic.h"
/*
5 Calculate (+ - * / %)
 - 0x5(1hex:opcode)(1hex:Pointer)(1hex:Pointer)(4hex:num1)(4hex:num2 if opcode is not ~)(4hex:Write)
 - Opcodes:
  - +:0
  - -:1
  - *:2
  - /:3
  - %:4
*/

void Opcode5(ull args){
	int op = getHexDigit(args,14);
	short num1,num2;
	
	if(getHexDigit(args, 13) == 1){
		num1 = memory[(args >> (4*8)) & 0xFFFF]; 
	}else{
		num1 = (args >> (4*8)) & 0xFFFF;
	}
	
	
	if(getHexDigit(args, 12) == 1){
		num2 = memory[(args >> (4*4)) & 0xFFFF];
	}else{
		num2 = (args >> (4*4)) & 0xFFFF;
	}
	
	
//	std::clog << std::hex << "\nDBG:num1=" << num1 << ",num2=" << num2 <<'\n' << std::dec;
	
	switch(op){
		case 0:
			memory[args & 0xFFFF] = num1 + num2;
			break;
		case 1:
			memory[args & 0xFFFF] = num1 - num2;
			break;
		case 2:
			memory[args & 0xFFFF] = num1 * num2;
			break;
		case 3:
			memory[args & 0xFFFF] = num1 / num2;
			break;
		case 4:
			memory[args & 0xFFFF] = num1 % num2;
			break;
	}
} 







#endif
