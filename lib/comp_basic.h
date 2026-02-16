#ifndef COMP_BASIC
#define COMP_BASIC

#include <iostream>
typedef unsigned long long ull ; 
extern short memory[65536];
extern int IP;
extern bool ZF,SF,OF,PF;

int getHexDigit(ull num, int n){
	return (num >> (4 * n)) & 0xF;
}

int getHexRange(ull num, int beg, int len){
	return (num >> (4 * beg)) & ((1 << (4 * len)) - 1);
}

void setFlags_SUB(short a,short b){
	short res = a-b;
	ZF=(res == 0);
	SF = (res < 0);
	OF=0;
	if ((a > 0 && b > 0) && res < 0) {
	  OF=1;
	}
	
	if ((a < 0 && b < 0) && res >= 0) {
	   OF=1;
	}
	res = res & 0xff;
	int cnt = 0;
	while(res){
		if((cnt & 1) == 1) cnt++;
		res = res >> 1;
	}
	cnt = cnt & 1;
	PF=!cnt;
} 

#endif
