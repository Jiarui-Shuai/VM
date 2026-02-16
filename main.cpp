#include "lib/opcode0_1.h" // Output & Input
#include "lib/opcode2_3.h" // Write  & Copy
#include "lib/opcode4.h"   // Calculate (& | ~ ^ << >>)
#include "lib/opcode5.h"   // Calculate (+ - * / %)
#include "lib/opcode6_8.h" // Jump & Compare
using namespace std;
short memory[65536] = { 0 };
/**
0 Output
1 Input
2 Write
3 Copy
4 Calculate (& | ~ ^ << >>)
5 Calculate (+ - * / %)
6 Jump
7 Jump-If
8 Compare
9 x++
a x--
f Exit
*/

//  1.CODE HERE
ull code[256] = {
	//0x600000000000000dull, // Jump to 0xD     
	0x8000000000000000ull,
	0x700000000000010eull,
	0x0000000000000048ull, // H                1
	0x0000000000000065ull, // e                2
	0x000000000000006cull, // l            3
	0x000000000000006cull, // l
	0x000000000000006full, // o
	0x000000000000002cull, // ,
	0x0000000000000077ull, // w
	0x000000000000006full, // o
	0x0000000000000072ull, // r
	0x000000000000006cull, // l
	0x0000000000000064ull, // d

	0x000000000000000aull, // \n
	0x1000000000000000ull, // cin >> memory[0]
	0x1000000000000001ull, // cin >> memory[1]
//	0x2000000000000100ull, // memory[0] = 0x0100
	0x5011000000010002ull, // memory[2] = memory[0] + memory[1]
	0x0000000000110002ull, // cout >> memory[2]
//	0x000000000000000aull,
//	0x0000000000110001ull, // cout >> memory[1]
	0x0000000000000001ull,  //16 hex digits
	0xf000000000000000ull,
	0x2000000022221111ull
};



int getOp(int id) {
	return (code[id] >> 60) & 0xF;  // 提取最高4位（16进制的第一个数字）
}

int IP = 0;

bool ZF = 0, SF = 0, OF = 0, PF = 0;


int main() {
	for (IP = 0; IP < 256; IP++) {
		int op = getOp(IP);
		switch (op) {
		case 0x0:
			Opcode0(code[IP]);
			break;
		case 0x1:
			Opcode1(code[IP]);
			break;
		case 0x2:
			Opcode2(code[IP]);
			break;
		case 0x3:
			Opcode3(code[IP]);
			break;
		case 0x4:
			Opcode4(code[IP]);
			break;
		case 0x5:
			Opcode5(code[IP]);
			break;
		case 0x6:
			Opcode6(code[IP]);
			break;
		case 0x7:
			Opcode7(code[IP]);
			break;
		case 0x8:
			Opcode8(code[IP]);
			break;
		case 0xf:
			return (code[IP] & 0xFFFFFFFF);
		}
	}
	return 0;
}

