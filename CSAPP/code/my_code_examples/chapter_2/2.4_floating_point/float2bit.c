#include <stdio.h>

//#define N 0.5
#define N 0.1

/*
 * Unions provide a way to circumvent the type systems of C, allowing a single object
 * to be referenced as different types.
 * Since different data types are all represent by bits, it is tricky to get the bit representation
 * of a floating object by take advantage of the property of unions in C.
 * See Chapter 3.9.2 in "CSAPP".
 *
 * */

union {
	float f;
	unsigned u;

} temp;

unsigned float_to_point(float f);


int main(void)
{
	unsigned u = float_to_point(N);
	printf("0x%.2x\n", u);
	return 0;
}


unsigned float_to_point(float f)
{
	temp.f = f;
	return temp.u;
}

