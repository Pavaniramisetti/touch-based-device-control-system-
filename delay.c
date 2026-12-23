#include "types.h"
void Delay_us(u32 tdly)
{
	tdly*=12;
	while(tdly--);
}
void Delay_ms(u32 tdly)
{
	tdly*=12000;
	while(tdly--);
	
}
void Delay_s(u32 tdly)
{
	tdly*=12000000;
	while(tdly--);
}
