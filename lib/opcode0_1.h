#ifndef OPCODE0_1_HDER
#define OPCODE0_1_HDER

#include "comp_basic.h"
/*
0 Output
  - 0x0(9hex:Unused)(2hex:0(is number:false))(2hex:0)(2hex-Char)
  or
  - 0x0(9hex:Unused)(1hex:1(is number:true))(1hex:Pointer?)(4hex-Number)
  - Output the Char or Number
  
1 Input
  - 0x1(10hex:Unused)(1hex:Pointer?)(4hex-ptr)
*/
void Opcode0(ull args){
	if(getHexDigit(args, 5) == 1) {
		if(getHexDigit(args, 4) == 1)
			std::cout << memory[(args & 0xFFFF)];
		else std::cout << (args & 0xFFFF); 
	}
	else std::cout << static_cast<char>(args & 0xFF);
}

void Opcode1(ull args){
	short ptr;
	if(getHexDigit(args, 4) == 1){
		ptr = memory[args & 0xFFFF];
	}else{
		ptr = args & 0xFFFF; 
	}
	std::cin >> memory[ptr];
}


#endif
