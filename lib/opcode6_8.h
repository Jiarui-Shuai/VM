#ifndef OPCODE6_8_HDER
#define OPCODE6_8_HDER

#include "comp_basic.h"

/*
6 Jump 
 - 0x6(13hex:unused)(2hex:where)
 - 0x6000 0000 0000 00ff
 - Jump to where
 
7 Jump-If
 - 0x7(12hex:unused)(1hex:opcode)(2hex:where)
 - opcodes:
  - 0 jmp: Any             Jump 
  - 1 je : ZF=1            Jump if Equal 
  - 2 jne: ZF=0            Jump if Not Equal
  - 3 jg : ZF=0&SF=OF      Jump if Greater
  - 4 jge: SF=OF           Jump if Greater or Equal
  - 5 jl : SF!=OF          Jump if Less
  - 6 jle: ZF=1 or SF!=OF  Jump if Less or Equal
  
8 Compare
 - 0x8(5:unused)(1hex:Pointer)(1hex:Pointer)(4hex:num1)(4hex:num2)
 - Compare and set Flags
*/ 

// Jump
void Opcode6(ull args){
	IP = (args & 0xFF)-1;
}

// Jump if
void Opcode7(ull args){
	int op = getHexDigit(args,2) ;
	switch(op){
		case 0:
			Opcode6(args);
			break;
		case 1: // JE 
			if(ZF == 1) Opcode6(args);
			break;
		case 2: // JNE
			if(ZF==0) Opcode6(args);
			break;
		case 3: // 3 jg : ZF=0&SF=OF      Jump if Greater
			if(ZF==0 && SF==OF) Opcode6(args); 
			break;
		case 4: // 4 jge: SF=OF           Jump if Greater or Equal
			if(SF==OF) Opcode6(args); 
			break;
		case 5: // 5 jl : SF!=OF          Jump if Less
			if(SF!=OF) Opcode6(args); 
			break;
		case 6: // 6 jle: ZF=1 or SF!=OF  Jump if Less or Equal 
			if(ZF==1 || SF!=OF) Opcode6(args); 
			break;
	}
}

void Opcode8(ull args){ // Compare
	
	short num1,num2;
	if(getHexDigit(args,9) == 1){
		num1=memory[((args >> 16) & 0xFFFF)];
	}else{
		num1=((args >> 16) & 0xFFFF); 
	}
	if(getHexDigit(args,8) == 1){
		num2=memory[((args) & 0xFFFF)];
	}else{
		num2=((args) & 0xFFFF); 
	}
	// Set Flags
	setFlags_SUB(num1,num2);
}
#endif
