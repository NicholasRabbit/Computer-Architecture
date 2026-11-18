## Note

Note that homework problems of each chapter have not yet been done.



## Chapter 1

### Practice problem 1.1

A.  T(new) = 20h 

It is 1.2x

## Chapter 2

### Practice Problem 2.6

Why the hexadecimal presentation of  `3510593.0` is `0x4A1F23E0` in the 3rd edition of the book and is `0x4A564504` in 2nd edition? 

I also got the later result.  Why is that? Perhaps the answer is wrong in the 3rd edition. 

### Practice Problem  2.29

![img](note-images/clip_image002.jpg)

 

### Practice Problem 2.34

![img](note-images/clip_image004.jpg)

### Practice Problem 2.35

I don’t understand problem 2.35 and find the solution later.

### Practice Problem 2.37

Aside  Security vulnerability in the XDR library  (after Practice problem 2.36, on Page 91)

$(2^{20}+1)*2^{12}= 2^{20}*2^{12} + 1*2^{12}=4,294,967,296 + 4,096$

Because $2^{20}$ is less than $2^{32}$(int: 4 bytes).

### Practice Problem 2.38

LEA instruction: $a<<k+b$ . LEA is abbreviated to "Load Effective Address".

As we know from the question,  $k \in {0,1,2,3}$ and `b` is 0 or `a`.

1. When b is 0, the computation is simply $a<<k$, which gives: 

   - For k = 0 : a << 0 = a

   - For k = 1 : a << 1= 2a

   - For k = 2 : a << 2 = 4a

   - For k = 3 : a << 3 = 8a

     Thus, when b=0b = 0b=0, we can compute the multiples: 1a,2a,4a,8a

2. When b is a, the computation becomes $a<<k+a$, which gives:

   - k = 0 : a << 0 + a = 2a
   - k = 1 : a << 1 + a = 3a
   - k = 2 : a<< 2 + a = 5a
   - k = 3 : a << 3 + a = 9a

​         Thus, when b=ab = ab=a, we can compute the multiples: 2a,3a,5a,9a.

​      In conclusion, the answer is `1a, 2a, 3a, 4a, 5a, 8a, 9a`.

###  Practice Problem 2.43 

As 

### Practice Problem 2.44 

Actually, some parts of the solution are incomprehensible. I will figure it out later.

### Practice Problem 2.45

| Fractional Value | Binary Representation | Decimal Representation |
| ---------------- | --------------------- | ---------------------- |
| $\frac{1}{8}$    | 0.001                 | 0.125                  |
| $\frac{3}{4}$    | 0.11                  | 0.75                   |
| $\frac{25}{16}$  | 1.1001                | 1.5625                 |
| $2\frac{11}{16}$ | 10.1011               | 2.6875                 |
| $1\frac{1}{8}$   | 1.001                 | 1.125                  |
| $5\frac{7}{8}$   | 101.111               | 5.875                  |
| $3\frac{3}{16}$  | 11.0011               | 3.1875                 |

### Practice Problem 2.46

1. The binary representation of $\frac{1}{10}$ is `0.0001 1001 1[0011]` in which the square brackets([]) means the repetition of specific bits. 

2. Elaboration of the answers of C and D.
   The answer is approximately $0.343$ seconds, which indicates that the clock or something to count time of  the Patriot Missile is about $0.343$  slower than the real time.  If the speed of an Iraqi missile is 
   $2000km$, $2000*0.343$  is 686 which is quite a big number and is definitely has disastrous effects.

### Practice Problem 2.47 

<img src="note-images/1735711837679.png" alt="1735711837679" style="zoom:67%;" />

### Practice Problem 2.48

<img src="note-images/1735711914139.png" alt="1735711914139" style="zoom: 67%;" />



## Chapter 3

### Practice Problem 3.10

```txt
Practice Problem 3.10
It is common to find assembly code lines of the form
xorl %edx,%edx
in code that was generated from C where no Exclusive-Or operations were
present.
A. Explain the effect of this particular Exclusive-Or instruction and what
useful operation it implements.
B. What would be the more straightforward way to express this operation in
assembly code?
C. Compare the number of bytes to encode these two different implementations of the same operation.
```

Why does `xorl %edx, %edx` only needs two bytes?

Here is my conclusion from the answer below: The operations such as `xor`, `add`, `sal` and so forth are also encoded in the CPU of IA32. So are the registers. They all have address or numbers in CPU, too. One byte (255) is enough to represent them all.  

In order to verify the solution disassembling assembly code `xorl %edx, %edx` and `movl $0, %edx` is necessary. 
First of all, we write a assembly code named `p3.10_xor_mov_compare.s`.

```assembly
# Instructions are omitted before the operations.
_start:
xorl %edx, %edx
movl $0, %edx
```

Secondly, compile it and disassemble the object file.

```assembly
# as -s p3.10_xor_mov_compare.s -o test_3_10.o
# objdump -d test_3_10.o
=========== disassebling result
test_3_10.o:     file format elf64-x86-64


Disassembly of section .text:

0000000000000000 <_start>:
   0:   31 d2                   xor    %edx,%edx  # 2 bytes
   2:   ba 00 00 00 00          mov    $0x0,%edx  # 5 bytes ('00 00 00 00' is $0)
   7:   cd 80                   int    $0x80
# Both '31' and 'ba' are operating code of CPU to represent 'xor' and 'mov', respectively. They are all hexadecimal numbers.
```



*The following answer is from ChatGPT.*

The instruction `xorl %edx, %edx` is compact because it takes advantage of **register-to-register encoding** in x86 assembly, which is optimized to use minimal bytes for operations that only involve registers. Here's a breakdown of why it requires only two bytes:

**1. Instruction Encoding Overview**

In x86 assembly, instructions are encoded using:

- **Opcode**: Specifies the operation (e.g., `XOR`).
- **ModR/M Byte**: Indicates the registers involved in the operation.

The `xorl %edx, %edx` instruction works like this:

- **Opcode**: For XOR between two 32-bit registers, the opcode is **`0x31`**.

- ModR/M Byte

  : Specifies both source and destination registers: 

  - The ModR/M byte consists of: 
    - **Mod**: Specifies the addressing mode (here, both operands are registers, so `Mod=11`).
    - **Reg/Opcode**: Specifies the first register (`%edx` → `010`).
    - **R/M**: Specifies the second register (`%edx` → `010`).

When the source and destination registers are the same, this compact encoding allows the operation to be represented in **just two bytes**.

------

**2. Exact Encoding for `xorl %edx, %edx`**

- **Opcode**: `0x31` (indicates XOR for two 32-bit registers).

- ModR/M Byte

  : Encoded as 

  ```
  0xD2
  ```

  : 

  - **Mod**: `11` (register-to-register mode).
  - **Reg**: `010` (indicating `%edx`).
  - **R/M**: `010` (indicating `%edx`).

Thus, the entire instruction is:

```
31 D2
```

This is exactly **two bytes** long.

------

**3. Why Only Two Bytes?**

1. **Efficient Encoding**: The x86 instruction set uses compact encoding for operations that involve only registers. This avoids the need to include additional bytes for immediate values or memory addresses.
2. **Redundancy Optimization**: Since both operands are the same register, the ModR/M byte can fully specify the operation without needing extra data.

------

**Comparison with `movl $0, %edx`**

For `movl $0, %edx`, the instruction must include:

- The opcode (`0xC7`) for moving an immediate value.
- The ModR/M byte to indicate the destination register.
- A 4-byte immediate value (`0`).

This results in a **5-byte instruction**:

```
C7 C2 00 00 00 00
```

In contrast, `xorl %edx, %edx` avoids the need for the immediate value and uses the register encoding directly, saving 3 bytes.

------

**Key Takeaways**

- **Encoding Efficiency**: The compact encoding of `xorl %edx, %edx` results in only two bytes (`31 D2`).
- **Optimization**: This is why compilers favour such instructions to zero out registers—it minimizes memory usage and instruction size, improving performance in tight loops or embedded systems.

### Practice Problem 3.17

![1735712093104](note-images/1735712093104.png)

### Practice Problem 3.20

<img src="note-images/1735712124725.png" alt="1735712124725" style="zoom:67%;" />![1735712199778](note-images/1735712199778.png)

### Practice Problem 3.21

<img src="note-images/1735712199778.png" alt="1735712199778" style="zoom:80%;" />

### Practice Problem 3.22

<img src="note-images/1735712284399.png" alt="1735712284399" style="zoom:67%;" />

<img src="note-images/1735712304508.png" alt="1735712304508" style="zoom:67%;" />

### Practice Problem 3.27

<img src="note-images/1739318597317.png" alt="1739318597317" style="zoom:50%;" />

<img src="note-images/1739318649755.png" alt="1739318649755" style="zoom:50%;" />

### Practice Problem 3.29

<img src="note-images/1740721377003.png" alt="1740721377003" style="zoom:67%;" />

### Practice Problem 3.32

<img src="note-images/1741160683128.png" alt="1741160683128" style="zoom:67%;" />

### Practice Problem 3.38

Page 272.

Notes:

> 1. "diagonal elements" are like `A[0][0],A[1][1]` and so forth. 
> 2. In this problem the number of both rows and columns is N and thus there are $N\times N$ elements in total.
> 3. The formula of computing diagonal elements is, for instance, `A[0][0] + (N+1) = A[1][1]`.

An elaboration of the assembly code.

```assembly
4 .L14
5 movl %edx, (%ecx, %eax)
# This instruction indicates that it moves "val" to the address in memory where 
# (%ecx,%eax) deferences. 
# A[0][0] = val or *ABase = val or (A + index) = val.
6 addl $68, %eax
# It scales an increment by the size of underlying data. Namely the size of an integer in 
# this example. The computation is "4*(N+1)=68".
7 cmpl $1088, %eax
# There are N*N elements in total; N*(N+1) beyonds the end of the last elements.
# 4*(N+1)*N=1088
```

An analysis of the solution of C code.

```c
void fix_set_diag_opt(fix_matrix A, int val) {
    // Move the value of the address of the place somewhere in memory where the pointer 
    // "ABase" references.
    int *Abase = &A[0][0];
    int index = 0;
    do {
        // 5 movl %edx, (%ecx, %eax). Move the "val" to the place where "Abase + index" 
        // references.
        Abase[index] = val;  
    }
}
```

### Practice Problem 3.39

```c
void sp_init(struct prob *sp)
{
    sp->s.x = sp->s.y;  // Note that it is 'sp->s.y' but not 's.y'.
    sp->p = &(sp->s.x); // NOT &(s.x) which is my wrong answer.
    sp->next = sp; // NOT '&(s.p)'. There isn't any 'p' in s.
}
```

### Practice Problem 3.40

| EXPR                                                         | TYPE    | Code                                                         |
| ------------------------------------------------------------ | ------- | ------------------------------------------------------------ |
|                                                              |         | `movw $ax, ($edx)`  <br /> # The register is `$ax` here.     |
| `&up->t1.d`<br /># It equals `&(up->t1.d)`, namely get the <br/> address of `up->t1.d`. | short * | `leal 2(%eax), $eax`<br /> `movl %eax, (%edx)`               |
| `up->t2.a`                                                   | int *   | `movl $eax, (%edx)`                                          |
| `up->t2.a[up->t1.s]`                                         | int     | `movl 4(%eax), %ecx`  <br /> # Get  data in `t1.s`.<br /> `movl (%eax, %ecx, 4), %eax`<br/> # Compute `t2.a[up->t1.s]` <br /> # And get the value of it<br /> `movl %eax, %ebx` |
| `*up->t2.p`<br /> # Get the object which the pointer references. | char    | `movl 8(%eax), %eax`<br /> `movb (%eax), %al`<br /> `movb %al, (%edx)` |

*I will review it later.* 

### Practice Problem 3.41

B.  `struct P2 (int i; char c; char d; int j;);`

```text
i 	c 	d	j   total	alignment
0	4	5	8  	12		4
```

They are 12 bytes in total because `c` and `d` are stored in adjacent spaces in memory and then followed by padding of 2 bytes. I thought it was 16 bytes. 

C. `struct P3 {short w[3]; char c[3];};`

```txt
w	c	total	alignment
0	6	10		2
```

There are 3 bytes in the char array `c` and then an extra byte added by compiler in order to respect the convention of alignment. 

D. `struct P4 {short w[3]; char *c[3]}`

N.B. `*c` is an array of pointer of char. Obviously, the size of any pointer is 4 bytes all the time in a Linux/IA32 machine.

```txt
w	c	total	alignment
0	8	20		4
```

Two bytes are added by compiler after `w` so that the size is 8 bytes in total which satisfies alignment requirement, namely the memory address is a multiple of 4 in this circumstance. 

### Practice Problem 3.42

Note that the code is compile on a Windows machine.

A. N.B. Small objects don't have to be aligned with the element with the largest size. If the size of an element is smaller than its preceded one in a "structure", it would be aligned with the larger precedent element. 

```txt
Objects	Size   Offset
a		4		0
b		2		4  # b is aligned with a so extra 2 bytes are added.
c		8		8
d		1		16 # d is 'char' but it should be aligned with c which comprises 8 bytes
e		4		20
f		1		24 # It is the same; 3 bytes are added.
g		8		32
h		4		40 # The first address starts at "40" for 'h'.
```

B. The total size of this structure would be 44 bytes if 4 more bytes were not added at the end of it in order to align `h` to `g`. But these 4 bytes should be added even though `h` is the last object in this structure.

C. A manoeuvre is that to rearrange all data elements in descending order of size when the size of them all equal a power of 2. So the solution is as follows.

Why should it be rearranged in a descending order?

As aforementioned, a smaller data element will be aligned with its larger precedent one. 

```txt
c g a e h b d f
8 8 4 4 4 2 1 1  # There are 32 bytes in total.
```



### Practice Problem 3.43

N.B. the hexadecimal numbers for characters from '0' to '9' range from `0x30` to `0x39`. 

Don't forget that there is always an terminating `null` at the end of a char array.

The machine is little-endian.

See [the attachment](.\Tutorials\Attachment of Practice Problems\Practice Problem-3.43.xlsx) of the answer of this problem.

A. The address of `buf` is stored at `-0x14(%ebp)`. 

B. Note that the hexadecimal of characters from '0' to '9' are 0x30 to 0x39.

Although the address of the array `buf` has been move to `(%ebp)` at line 9, it is used as an arguments. The characters from the standard input are stored at the `buf` started at `0x14(%ebp)`. 

Don't forget the last terminal `'\0'` of the array. As a result there are 25 characters in total. 

C. It is trying to return `0x8048600` since the least significant byte of the return address has been corrupted. 

D. `%ebx, %esi, %edi and %ebp` have been corrupted when  `getline` returns. 

E. There is always an extra `\0` at the end of an array, therefore, the arguments of `malloc` should be added by 1.  Besides, the code should check whether the return value `result` is `NULL` or not. 

### Practice Problem 3.44

to be reviewed...

### Practice Problem 3.45

to be reviewed...

### Practice Problem 3.46

A. 

256 terabytes equals $256\times 1024= 262,144 (gigabytes=GB)$.

In 2010, $1000 can pay 16.3 gigabytes so the factor is 

$factor = 262,144 \div 16.3 \approx 1.608 \times 10^4$. Then we get an equation: $1.48^t = 1.608 \times 10^4$.

t is approximately 25. 

### Practice Problem 3.50

1. Note that there are fixed orders of the arguments in a function.

![1752810694465](note-images/1752810694465.png)

2. There size of the pointer of any data type is 64 bits in a x86-64 machine, so `(%rdx)` might be an integer pointer. 
3. By the convention in Figure 3.40, we can know that `%edi` is the first argument and is added by a pointer `%(rdx)` in the third place. Therefore, we can infer that `x` is the first argument and its type is integer. Apparently, `%(rdx` is an integer pointer `int ` which stores `t`. 
4. In the line 4: `movslq %edi, %rdi`, we can infer that `t` is a sign integer. `%rsi` is a sign long, so `*q` is a pointer of signed long type in the second place.

### Practice Problem 3.52

My answers are different from the standard ones on the book, but, in general, they are correct except for the answer of question D. 

A. `%rbx` is used to store the original value of the argument `x`.

B. `pushq %rbx` indicates that the `x` of the caller's  is stored in the stack. 

`pop1 %rbx` means that the `x` of a callee's is restored to `%rbx`. 

C. 

```assembly
rfact:   # The start of a function.
	pushq %rbx  # Move the value in %rbx to the top of the current stack.
	movq %rdi, %rbx # Since 'x' is in %rdi, this instruction moves it to %rbx.
	movl $1, %eax  # Move the immidiate 1 to %eax.
	testq %rdi, %rdi  # To test the logical operation of x&x.
	jle .L11  # If "x&x" is less than or equals 0, jump to L11.
	leaq -1(%rdi), %rdi  # Decrement x by 1.
	call rfact   # Calling the function "rfact"
	imulq %rbx, %rax  # x multiply the return value of rfact.
.L11
	popq %rbx  # Pop out the return of a callee to %rbx. 
	ret  # return. 
```

D. The register `%rsp` was not used. (Wrong!)

## Chapter 4

### Practice Problem 4.1

Note that the code starts at address of `0x100` means that the first byte of the byte encoding of the Y86 instructions is in it. The following sequence of code is put behind it.

### Practice Problem 4.3

Tips:

- In Y86 instruction set, there isn't any instructions adding an immediate to a register directly. Consequently, any operation of adding an immediate to a register in IA32 should be decomposed two instructions in Y86. As an illustration, `addl $4 %ecx` is converted to `irmovl $4 %ebx` and `addl %ebx, %ecx` as we can see in Page 380.
- There are only a few Y86 instruction set and note the  type of operands which are different of that of IA32. Some complicated Instructions that are not included in Y86 should be implemented with multiple Y86 instructions. 

The C code of the problem is as follows.

```c
#include <stdio.h>
int rSum(int *Start, int Count)
{
	if (Count < 0)
		return 0;
	return *Start + rSum(Start + 1, Count - 1);
}
```



The following assembly code was generated by the following command in a x86_64 machine. 

`> gcc -S -m32 p4.3_rSum.c  -o test_rSum_32.s ` 

The IA32 code which was generated in my machine is different from the answer due to the version of two machines. I converted my IA32 code to Y86 assembly.

```assembly
	.file	"p4.3_rSum.c"
	.text
	.globl	rSum
	.type	rSum, @function
rSum:
.LFB0:
	.cfi_startproc
	pushl	%ebp
	.cfi_def_cfa_offset 8
	.cfi_offset 5, -8
	movl	%esp, %ebp
	.cfi_def_cfa_register 5
	pushl	%ebx
	subl	$20, %esp
	.cfi_offset 3, -12
	cmpl	$0, 12(%ebp)  # "Count" is in 12(%ebp) of the current stack frame.
	jns	.L2 # If the latest condition code indicates 12(%ebp) is Nonnegative, jump to .L2
	movl	$0, %eax
	jmp	.L3
.L2:
	movl	8(%ebp), %eax # Move "Start"(the value of a pointer, the address) to %eax.
	movl	(%eax), %ebx  # Move "*Start"(the value of a variable) to %ebx.
	movl	12(%ebp), %eax # Move "Count" to %eax.
	leal	-1(%eax), %edx # Count - 1.
	movl	8(%ebp), %eax # Move "Start"(address, pointer) to %eax.
	addl	$4, %eax  # Start + 1.
	movl	%edx, 4(%esp) # Move "Count" to 4(%esp)
	movl	%eax, (%esp)  # Move "Start"(the value of a pointer, address) to (%esp)
	call	rSum 
	addl	%ebx, %eax # Add "*Start" to "Count".
.L3:
	addl	$20, %esp 
	popl	%ebx  # The value of %eax of the previous stack is in (%esp).
	.cfi_restore 3
	popl	%ebp
	.cfi_restore 5
	.cfi_def_cfa 4, 4
	ret
	.cfi_endproc
.LFE0:
	.size	rSum, .-rSum
	.ident	"GCC: (GNU) 4.8.5 20150623 (Red Hat 4.8.5-44)"
	.section	.note.GNU-stack,"",@progbits
```

Y86 code

```assembly
rSum:
pushl	%ebp
movl	%esp, %ebp
pushl	%ebx
# The following two instructions implement `subl $20, %esp` in IA32.
irmovl	$20, %ecx
subl	%ecx, %esp   
# compl 12(%ebp)
mrmovl	12(%ebp), %ecx
andl	%ecx, ecx
jns		.L2
irmovl	$0, %eax
jmp		.L3

.L2
mrovl	8(%ebp), %eax
mrovl	(%eax), %ebx 
mrovl	12(%ebp), %eax
# leal	-1(%eax), %edx
subl	$1, %eax
rrmovl	%eax, %edx
mrmovl	8(%ebp), %eax
# addl	%4, %eax
irmovl	$4, %ecx
rrmovl	%ecx, %eax
rmovl	%edx, 4(%esp)
rmovl	%eax, (%esp)
call	rSum
addl	%ebx, %eax
.L3:
irmovl	$20, %ecx
rrmovl 	%ecx, %esp
popl	%ebx
popl	%ebp
ret
```

### Practice Problem 4.6

Embed assembly code to C.

See `CASPP/code/pratice_problems`

### **Practice Problem 4.7**

Embed assembly code to C.

See `CASPP/code/pratice_problems`

1. After reading the stages of Y86 instruction, we can now know why `pushl %esp`push the original value of `%esp` to its current stack. See practice problem 4.7 and 4.13.

2. The order of two instructions in Write back stage of `popl rA` shouldn't be changed. 

   > R[%esp] $\leftarrow$ valE
   >
   > R[rA] $\leftarrow$ valM

   As we test `pushl %esp` in Practice Problem 4.7, `popl %esp` will move `(%esp)` to `%esp`; in this stage, R[%esp]  $\leftarrow$ valE is executed first and is incremented by 4. Then, R[rA] $\leftarrow$ valM (R[%esp] $\leftarrow$ valM)  indicates that the incremented valued  in `%esp` is overwritten by `valM`. 

   See practice problem 4.7 and 4.14. 

### Practice Problem 4.11

```assembly
1 0x000: 30f209000000 	| irmovl $9, %edx
2 0x006: 30f315000000 	| irmovl $21, %ebx
3 0x00c: 6123 			| subl %edx, %ebx # subtract
4 0x00e: 30f480000000 	| irmovl $128,%esp # Problem 4.11
5 0x014: 404364000000 	| rmmovl %esp, 100(%ebx) # store
6 0x01a: a02f 			| pushl %edx # push
7 0x01c: b00f 			| popl %eax # Problem 4.12
8 0x01e: 7328000000 	| je done # Not taken
9 0x023: 8029000000 	| call proc # Problem 4.16
10 0x028: 				| done:
11 0x028: 00 			| halt
12 0x029: 				| proc:
13 0x029: 90 			| ret # Return	
```

**Figure 4.17 Sample Y86 instruction sequence**



| Stage      | Generic  `irmovl V, rB` | Specific `irmovl $128, %esp`                                 |
| ---------- | ----------------------- | ------------------------------------------------------------ |
| Fetch      |                         | `irmovl $128, %esp`  <br />$icode:ifun \leftarrow M_1[0x00e] =3:0$ <br />rA:rB $\leftarrow M_1$[0x00f]= f:4 <br />valC $\leftarrow M_4$[0x010]=0x00,00,00,80(128).  It is little endian. <br />valP $ \leftarrow $0x00e + 6 = 0x014 |
| Decode     |                         |                                                              |
| Execute    |                         | valE $\leftarrow$ 0 + 128 = 128                              |
| Memory     |                         | Nothing happened                                             |
| Write Back |                         | R[%esp] $\leftarrow$ valE = 128                              |
| PC update  |                         | PC $\leftarrow$ valP = 0x014                                 |

### Practice Problem 4.12

See Figure 4.17 in Practice Problem 4.11.

Note that `%esp` is 124 now. 

| Stage      | Generic <br />`popl rA`                                      | Specific<br />`popl %eax`                                    |
| ---------- | ------------------------------------------------------------ | ------------------------------------------------------------ |
| Fetch      | icode:ifun $\leftarrow$ $M_1$[PC]<br />rA:rB $\leftarrow$ $M_1$[PC+1]<br />valP $\leftarrow$ PC + 2 | icode:ifun $\leftarrow$ $M_1$[0x01c] = b:0<br />rA:rB $\leftarrow$ $M_1$[0x01d] = 0:f  <br />valP $\leftarrow$ 0x01c + 2 = 0x01e |
| Decode     | valA $\leftarrow$ R[%esp]<br />valB $\leftarrow$ R[%esp]     | valA $\leftarrow$ R[%esp] = 124<br />valB $\leftarrow$ R[%esp] = 124 |
| Execute    | valE $\leftarrow$ valB + 4                                   | valeE $\leftarrow$ 124 + 4 = 128                             |
| Memory     | valM $\leftarrow$ $M_4$[valA]                                | valM $\leftarrow$ $M_4$[128] (**Wrong!!**)                   |
| Write Back | R[%esp] $\leftarrow$ valE<br />R[rA] $\leftarrow$ valM       | R[%esp] $\leftarrow$ 128<br />R[%eax] $\leftarrow$ 9         |
| PC update  | PC $\leftarrow$ valP                                         | PC $\leftarrow$ 0x01e                                        |

My answer is wrong in the Memory Stage and the correct answer is "valM $\leftarrow$ $M_4$[124] = 9"

What effect does this instruction execution have on the registers and PC?

The instruction sets %eax to 9, sets the stack pointer %esp to 128 and increments the program counter by 2. 

### Practice Problem 4.13

*What would be the effect of the instruction `pushl %esp` according to the steps listed in Figure 4.20? Does this conform to the desired behaviour for Y86, as determined in Problem 4.6?*

(1) The instruction `pushl %esp` will push the original value of `%esp` to the stack and then increment its value by 4, which accords to the steps list in Figure 4.20. It obtains the original value of `%esp` and move it to valA in the Decode stage and then move this value to $M_4$[valE] $\leftarrow$ valA in the Memory stage. 

(2) Of course it conforms the desired behaviour of Y86, as we find in Problem 4.6.

### Practice Problem 4.14

Assume the two register writes in the write-back stage for `popl` occur in the order listed in Figure 4.20. What would be the effect of executing `popl %esp`? Does this conform to the desired behaviour for Y86, as determined in Problem 4.7?

(1) `popl %esp` will move the value in the current stack to `%esp` as we test in practice problem 4.7.

(2) Definitely it conforms the desired behaviour for Y 86, as determined in Problem 4.7.



### Practice Problem 4.15

In IA 32 and Y86, instructions of conditional moves is executed implicitly. As an illustration, `cmovle %eax, %ebx` computes `%ebx - %eax`; it is not like `subl %eax, %ebx` that we can read. The computation of `cmovle`  is done in ALU automatically and Conditional Codes(CC) are updated simultaneously.  Consequently, in this problem, we can retrieve the value after any conditional moves. 

Solution of this problem:

We can get conditional code in the Execute stage and use it as a condition to test if the value in rA should be moved to rB.

| Stage      | `cmovXX rA, rB`                                              |
| ---------- | ------------------------------------------------------------ |
| Execute    | valE $\leftarrow$ 0 + valA<br />Cnd $\leftarrow$ Cond(CC, ifun)    // added |
| Memory     |                                                              |
| Write Back | if (Cnd) R[rB] $\leftarrow$ valE                             |

Below is my answer. Could I write "R[rB] $\leftarrow$ Cnd ? valE : valB" as the example  of `jxx Dest` in Figure 4.21? To be proved.

| Stage      | `cmovXX rA, rB`                                              |
| ---------- | ------------------------------------------------------------ |
| Execute    | valE $\leftarrow$ 0+valA <br />valB $\leftarrow$ R[rB]   // get the original value in rB |
| Memory     |                                                              |
| Write Back | R[rB] $\leftarrow$ Cnd ? valE : valB   // as `jxx Dest` in Figure 4.21 |



### Practice Problem 4.16

| Stage      | Generic `call Dest`                                          | Specific `call 0x029`                                        |
| ---------- | ------------------------------------------------------------ | ------------------------------------------------------------ |
| Fetch      | icode:ifun $\leftarrow$ $M_1$[PC]<br />valC $\leftarrow$ $M_4$[PC + 1]<br />valP $\leftarrow$ PC + 5 | icode:ifun $\leftarrow$ $M_1$[0x023]<br />valC $\leftarrow$ $M_4$[0x024] = 0x29<br />valP $\leftarrow$ 0x23 + 0x5 = 0x28 |
| Decode     | valB $\leftarrow$ R[%esp]                                    | valB $\leftarrow$ R[%esp] = 128                              |
| Execute    | valE $\leftarrow$ valB + (-4)                                | valE $\leftarrow$ 128 + (-4) = 124                           |
| Memory     | $M_4$[valE] $\leftarrow$ valP                                | $M_4$[124] $\leftarrow$ 0x28                                 |
| Write Back | R[%esp] $\leftarrow$ valE                                    | R[%esp] $\leftarrow$ 124                                     |
| PC update  | PC $\leftarrow$ valC                                         | PC $\leftarrow$ 0x29                                         |

The register `%esp` is set to 124, the PC is set to 0x29, and the memory in the address 124 is updated  to 0x28. 



### Practice Problem 4.18

My answer is as follows, which is wrong.

```txt
int srcB=[
	icode in {IIRMOL, IRRMOVL, IRMMOVL, IMRMOVL, IOPL}: rB;
	icode in {IPUSHL, IPOPL}:RNONE
]
```

The correct solution is:

```txt
int srcB=[
	icode in {IOPL, IRMMOVL, IMRMOVL}:rB;
]
```

### Practice Problem 4.22

Note that `cmovXX` is derived from `rrmovl`, therefore, all of the operands are registers. 

### Practice Problem 4.26

A. In order to maximise the throughput, we should minimise the latency of each stages. The register should be added after stage C. After that, the combinational logic consisting of A, B, and C has latency of 170 ps and the combinational logic including of D, E, and F has latency of 130 ps. 

The throughput is:  1/190 * 1000/1 $\approx$ 5.26 GIPS. 

The latency is 190 * 2 = 380 ps. 

B. The first register should be inserted after block B and the second should be inserted after block D. 

The throughput is: 1/(110 + 20) * 1000/1 $\approx$ 7.69 GIPS. 

The lantency is: (110 + 20) * 3 = 390 ps. 

C. The first register should be inserted after block A, the second is inserted after block C and the last one is inserted after D. As a result, the maximum delay of every stages is 90 + 20 = 110 ps(B + C). 

The throughput is: 1/(90 + 20) * 1000/1 $\approx$ 9.09 GIPS. 

The lantency is: (90 + 20) * 4 = 440 ps. 

D. The minimum number of stages with maximum throughput is 5 stages. We should insert registers after every block except for block E and F, which are in the fifth stage. 

Since the minimum latency of each single stage is 80 ps, namely the block A, it is implausible to achieve less latency than that. Hence, Combining E and F generates the same latency and the sum of latency of any other two blocks exceeds 80 ps. 

The throughput is: 1/(80 + 20) * 1000/1 = 10 GIPS. 

The lantency is: (80 + 20) * 5 = 500 ps. 

### Practice Problem 4.27

A. The latency is `300 + 20*k`. The throughput is `1/(300/k + 20) * 1000/1`.

B. ${1 \over {300 \over k} + 20} \times {1000 \over 1} = {1000k \over {300 + 20k}}$. When k is approaching infinity, the throughput is ${1000 \over 20} = 50$, meanwhile, the latency is also infinite. 



### Practice Problem 4.28

Why does the solution of problem 4.28 say that "we cannot yet determine whether the data memory will generate an error signal for this instruction" ? 

The reason is that in a pipelined processor the previous stage is the decode stage when the current instruction is in the fetch stage. It doesn't like that in a SEQ in which the next instruction is going to be executed only if the whole stages, including the memory and write back stage, are completed.  Thus, it said "we cannot yet determine..."

```txt
int f_stat = [
	!instr_valid : SINS 	 # Note that there is a `!` prefixing "instr_valid". Valid!
	icode == IHALT : SHLT
	imem_error : SADR
	1 : SAOK
]
```

### Practice Problem 4.29

```assembly
int d_dstE = [
	D_icode in {IIRMOVL, IRRMOVL, IOPL} : D_rB;
	D_icode in {IPUSHL, IPOPL, IRET, ICALL} : RESP;
	1 : RNONE;	# Don't write any register. 

];
```



### Practice Problem 4.30

Paraphrase the question and answer it:

```assembly
1 irmovl $5, %edx 
2 irmovl $0x100,%esp 
3 rmmovl %edx,0(%esp)
4 popl %esp
5 rrmovl %esp,%eax
```

It asks us to reverse the third and fourth cases in the in the HCL description for forwarding `d_valA`. What does it happen to the `rrmovl %esp, %eax` instruction in line 5? 

```assembly
int d_valA = [
    D_icode in {ICALL, IJXX} : D_valP;  # Use increment PC
  	d_srcA == e_dstE : e_valE; 	#Forward valE from execute stages of previous instruction
  	d_srcA == M_dstM : m_valM; 	#Forware valM from memory  	(the third case)
  	d_srcA == M_dstE : M_valE; 	#Forware valE from memory	(the fourth case)
  	d_srcA == W_dstM : W_valM; 	#Forware valM from write back	(five)
  	d_srcA == W_dstE : W_valE; 	#Forware valE from write back	(six)
  	1 : d_rvalA; # Use the value read from the register file
];
```

As in the answer of problem 4.7, writing `valM` to `dstM` has higher priority than `valE` to `dstE` by convention. If these two cases are reversed, the `popl %esp` instruction in line 5 will move `valE`, which is the incremented value of `%esp` to the operand: `%esp`. That violates the convention set by the processor. 

By the way, there is a load-use hazard when `5 rrmovl %esp, %eax` is forwarding in its decode stage, because `4 popl %esp` is at the execute stage. It would stall for one cycle until the `4 popl` enters into the memory stage. Then both `valE` and `valM` are computed. 

### Practice Problem 4.31

If the five and six cases were reversed, `W_valE` will precede `W_valM`. Then the error occurring is like that in problem 4.30. If we add two `nop` between line 4 and 5 in the assembly code in problem 4.30. `rrmovl %esp, %eax` will use `W_valE` instead of `W_valM`; that is a wrong priority. 

### Practice Problem 4.32

My answer is :

```assembly
int d_valB = [
	D_icode in {ICALL, IRET} : d_valB;  # This case is not needed, because these instructions haven't srcB as operands. 
	d_srcB == e_dstE : e_valE;
	d_srcB == M_dstM : m_valM;
	d_srcB == M_dstE : M_valE;
	d_srcB == W_dstM : W_valM;
	d_srcB == W_dstE : W_valE;
	1 : d_valB;
];
```

### Practice Problem 4.33

The second case in the HCL code for `d_valA` , which is in the forwarding code of Decode Stage, is as follows: 

```assembly
int d_valA = [
    D_icode in {ICALL, IJXX} : D_valP;  # Use increment PC
  	d_srcA == e_dstE : e_valE; 	#Forward valE from execute stages of previous instruction. (The second case.)
  	# ...
  	1 : d_rvalA; # Use the value read from the register file
];
```

Note that `e_dstE` is the register ID computed by ALU and it is not necessarily as same as `E_dstE` in the pipeline register E, because some conditional move will not be taken. See the `e_Cnd`  in Figure 4.58. If the condition is not taken, `e_dstE` will be `RNONE`. If we use `E_dstE` as it said in the question, the forwarding value by following instructions will be incorrect. 

Let me use the answer of this problem as an example to explain what will happen. 

```assembly
1 irmovl $123, %eax
2 irmovl $321, %edx
3 xorl %ecx, %ecx		# CC = 100, Zero Flag is 1, namely the result is 0.
4 cmovne %eax, %edx	# Not taken; not transfered.
5 addl %edx, %edx
```

Normally and by the rule, `xorl` instruction set the Conditional Code to 100 so the zero flag is 1. Thus, `comvne %eax, %edx` will not move and the `e_dstE` will be set to `RNONE`. The `%edx` will NOT be altered, the forward value from line 2 is the correct one: `0x321`. 

If we use `E_dstE` in the pipeline register of Execute Stage of `4 cmovne %eax, %edx`, because, as aforementioned, the processor forwards value in matched registers from the nearest previous instruction. The decode stage of `5 addl %edx, %edx`  doesn't forward instruction in line, but line 4. 

The HCL of altered design  is as follows: 

```assembly
# Altered HCL code
int d_valA = [
    D_icode in {ICALL, IJXX} : D_valP;  # Use increment PC
  	d_srcA == E_dstE : e_valE; # It is altered to E_dstE.
  	# ...
  	1 : d_rvalA; # Use the value read from the register file
];
```

When the decode stage in `addl %edx, %edx` is forwarding, the processor finds that the `E_dstE` of  `cmovne %eax, %edx`  equals to its `d_srcA(%edx)`, so it takes the value regardless of the condition will be taken or not. Then it generates the wrong result: `0x123 + 0x321 = 0x444`.

### Practice Problem 4.34

My wrong answer is as follows:

```assembly
int m_stat = [
	# It is "M_icode", furthermore, there is no need to test it.
	W_icode == IHALT : SHLT;	
	dmem_error : SADR;
	# m_stat only needs to receive the passing value from previous pipepline registers.
	1 : SAOK;
];
```

The correct answer is :

```assembly
int m_stat = [
	dmem_error : SADR;
	1: M_stat;
];
```

### Practice Problem 4.35

**NB:** Note that both 4.35 and 4.36 ask us to write assembly-language code to cause the combination A and B in Figure 4.67, because they don't arise very often. We need write to test whether the control logic of the pipeline processor can handle it correctly.

We need write an assembly-language program to test whether "Actions for pipeline control logic" in Figure 4.66 of a pipeline processor can handle multiple special control conditions, namely a combination of "Mispredict branch" and "Processing ret". See the note of this section. 

```assembly
# Code to generate a combination of not-taken branch and ret
	irmovl Stack, %esp
	irmovl rtnp,%eax
	pushl %eax   	# Set up return pointer
	xorl %eax,%eax  # Set Z condition code
	jne target		# Not taken (First part of combination)
	irmovl $1,%eax	# Should execute this
	halt
target: ret			# Second part of combination
	irmovl $2,%ebx  # Should not execute this
	halt	

rtnp:
irmovl $3,%edxhalt # Should not execute this
·pos 0x40
Stack:
```

### Practice Problem 4.36

Sadly, I can't write an appropriate to cause "Combination B" to arise. The code below is the correct answer and I am trying to assimilate it. 

```assembly
# Test instruction that modifies %esp followed by ret
    irmovl mem, %ebx
    mrmovl 0(%ebx),%esp # Sets %esp to point to return point 
    ret 	# Returns to return point
    halt 	#
rtnpt:	irmovl $5,%esi
		halt 	# Return point
·pos 0x40
mem:	.long stack		# Holds desired stack pointer
·pos 0x50
stack:
.long rtnpt	# Top of stack: Holds return point
```

*Explanation of terminology:* 

`mem` holds the address of `stack`, and `stack` holds the address of  `rtnpt`. If we use a form of reference to show that, it is: `(mem) -> stack; (stack) -> rtnpt`. 

Thus, `irmovl mem, %ebx` moves the value of `stack` to `%ebx`. Since `(stack) -> rtnpt`, `0(%ebx) -> rtnpt`.  

*Why can't the Y86 pipeline control logic operate correctly if "Combination B" arises ?* 

When `mrmovl 0(%ebx),%esp` is at the Execute Stage, `ret` is at the Decode Stage so it needs the value of `%esp`. However, the value of `%esp` will not be known until the Memory Stage of `mrmovl...`. `ret` must be stalled for one cycle. The control logic of Combination B at the Decode Stage is `bullble + stall`, which means the Decode Stage will be added a "bubble". That's not IA32 needs because `ret` has to enter the Decode Stage from Fetch Stage and one cycle is wasted. 

### Practice Problem 4.37

From Figure 4.64, 4.66 and 4.67,  we know the pipeline register D only stall for "load/use hazard".

```txt
bool D_stall = 
	# load/use hazard
	E_icode in {IMRMOVL, IPOPL} && E_dstM in {d_srcA, d_srcB};
```

### Practice Problem 4.38

We know that pipeline register E is added with a bubble when there are "load/use hazard" and "Mispredicted branch" from Figure 4.64, 4.66 and 4.67. 

```txt
bool E_bubble = 
	# load/use hazard
	(E_icode in {IMRMOVL, IPOPL} && E_dstM in {d_srcA, d_srcB})
	# or Mispredicted branch
	(E_icode = IJXX && !e_cnd)
```

### Practice Problem 4.39

This problem is rather difficult. Let's analyses and do it one small step by one.

First of all, what instructions invoke the `set_cc`? 

Only the `IOPL` can cause the Condition Code to be altered. 

When will `IOPL` invoke the `set_cc` ? 

From Figure 4.18, we know that "Condition Code"  is set at the "Execute Stage" of `OPl`. However, it can NOT update the CC when there is an previous excepting instruction at the "Memory Stage" or "Write Stage" due to the constraints of IA32. 

Thus, my answer is: 

```txt
bool set_cc = 
	E_icode == IOPL &&
	m_stat == SAOK && W_stat == SAOK; 
```

The answer from the book.

```txt
bool set_cc = 
	E_icode == IOPL &&
	!m_stat in {SADR, SINS, SHLT} && !m in {SADR, SINS, SHLT};
```

Are they equivalent to each other? 

### Practice Problem 4.40

Since the Memory Stages of the three conditions are all "normal" in Figure 4.66, how can we know when the processor injects a bubble to the Memory Stage? 

When there is an exception, a bubble will be injected to the memory stage. Once an excepting instruction has passed through the Memory Stage or the Write Back Stage, a bubble is being injected to the Memory Stage. Hence, the answer is:

```txt
bool M_bubble = 
	m_stat in {SADR, SINS, SHLT} || W_stat in {SADR, SINS, SHLT};
```

For `W_stall`, when an excepting instruction reaches the Write Back Stage, this stage should be stalled and then the instruction should be cancelled. Attention should be paid is that the Memory Stage should not be stalled, or the excepting instruction will not enter into the Write Back Stage. 

```txt
bool W_stall = 
	W_stat in {SADR, SINS, SHLT};
```

### Practice Problem 4.41

If the successful rate is 65%, the condition frequency is 35%. As a result, we get

$0.20 \times 0.35 \times 2 = 0.14$

## Chapter 5 

### Practice Problem 5.1

The result is 0. 

### Practice Problem 5.2

We can use elementary algebra to solve this problem.

When `60 + 35n < 136 + 4n`,  `n <= 2` since `n` is an integer. 

Assume `136 + 4n < 157 + 1.25n`, we get `n <= 7`. 

In conclusion, if `n <= 2`, version 1 is the fastest. If `2 < n <= 7`, version 2 is the fastest. If `n > 7`, it is version 3. 

### Practice Problem 5.3

Assume `x = 10` and `y = 100`.

For A, `min` is called only once when `i` is initialised. The condition is `10 < max(x, y)`, which is `10 < 100`. Hence, the condition will be tested 90 times so that the `max()`, `incr()` and `square()` are going to be called 90 times, too.

For B, since `i` is initialised as the result of `max()`, this function is called only once. After that, the condition is `100 >= min(x, y)`, which is equivalent to `100 >= 10`. Consequently,  `min())`, `incr()` and `square()` are called 91 times. 

For C, both `min()` and `max()` are only called once. The condition is `10 < 100`, therefore, `square()` and `incr()` are going to be called 90 times. 

```txt
Code 	min		max		incr	square
A		1		90		90		90
B		91		1		91		91		# This answer for B is wrong.
C		1		1		90		90
```

The result of B is wrong because `i = max(x, y) -1 = 99` and the condition is `99 >= min(x, y)`. `min(x,y)` executes one more times than `incr` and `square`, which is the last test when it fails the test. 

```txt
Code 	min		max		incr	square
B		91		1		90		90
```

### Practice Problem 5.4

A. In the assembly code of `compiled -O2` , the `%xmm0` acts as the sum while in `compiled -O1` it is just a temporary register to store the result computed on every loop. 

B. No, it will not. The reason is that `(%r12)` and `(%rax, %rdx, 4)` may reference the same memory space when there is *memory aliasing*. 

C. The optimised version of assemble code preserved the same behaviour of the source code, because it just omitted the reading instruction for `*dest`,  namely reading `(%rbp)` from memory in `compiled -O1` . We can see that in the optimised assembly code the sum is written to `(%r12)`(`*dest` at it) on every loop. That is still an unneeded memory reference. 

### Practice Problem 5.5

A. On each loop, it performs 2 multiplications and 1 addition. Hence, there are 2*n multiplications and n additions for degree n. 

```c
for () {
    result += a[i] * xpwr; 	// 1 multiplication and 1 addition.
    xpwr = x * xpwr;		// 1 multiplication.    
}
```

B. It is `xpwr = x * xpwr` that limits the performance. The computation can not begin on each iteration until the computation completes of the previous iteration, because it needs the updated value of `xpwr`. 

### Practice Problem 5.6

A. There are 1 multiplication and 1 addition on each loop, therefore, there are n multiplication and n addition for degree n. 

B. As the data dependencies of `xpwr`in problem 5.5, the computation of `x*result` can not begin until the previous iteration for updating `result` completes. 

C. Although there are more multiplication in the `poly(...)` in problem 5.5, the highest CPE is 5.00 for the multiplication of `xpwr = x * xpwr`. The CPE of addition of in `result += a[i] * xpwr;` only needs 5.00 of CPE, which is not the limit of performance. They may run simultaneously in modern processors to achieve high performance. 

 Whereas, for the code in problem 5.6: `result = a[i] + x * result; ` the addition needs the computation of multiplication to complete and that results in the CPE of 8.00. Consequently, the function in Problem 5.5 can run faster than that in this Problem 5.6. 

### Practice Problem 5.7

Before unrolling the loop by a factor of `k=5`, we should assimilate the program `combine5` which unrolls the loop by the factor of 2. What is the value of `limit`? Since `i` is is increased by 2, the factor, on each loop and `i+1` must not exceed the boundary of the array, the first loop it to compute `(acc OP data[0]) OP data[1]`. For normal loop without unrolling, `i < length`, but for unrolling loops, `i < length - (factor -1)` which is `i < length -1` when the `factor` is 2. 

The answer is as follows:

```c
long int limit = length - 4;
for (i = 0; i < limit; i+=5) {
    acc = (acc OP data[i]) OP data[i+1];
    acc = (acc OP data[i + 2]) OP data[i+3];
    acc = acc OP data[i + 4];
}

/* If the length is not a multiple of the factor, compute the rest elements. */
for (; i < length; i++) {
    acc = acc OP data[i];
}
```

### Practice Problem 5.8

See [the attachment of problem 5.8](.\Tutorials\Attachment of Practice Problems\Practice Problem-5.8.xlsx).

(1) `r = ((r * x) * y) * z	 /* A1 */`;

![1780265685483](note-images/1780265685483.png)

For the A1, we can see there is dependency of data between three computations which involves `r` . 

(2) `r = (r * (x * y)) * z;	/* A2 */`

<img src="note-images/1780267526354.png" alt="1780267526354" style="zoom:50%;" />

I forgot an arrow from the first `load` to the first `mul`. The processor reads `x` and `y` from memory. 

There is dependency of data between two consecutive `mulss`es. 

(3)  `r = r * ((x * y) * z)`

![1780442662076](note-images/1780442662076.png)

(4) A4 is almost as same as A3.

(5) `r = (r * x) * (y * z)`

<img src="note-images/1780442683958.png" alt="1780442683958" style="zoom:50%;" />

The graphs in my answer are not different from that in the correct in the textbook. To be reviewed. 

### Practice Problem 5.8

My answer is: 

```c
while (i1 < n && i2 < n) {
    int min = src1[i1++] < src2[i2++] ? src1[i1++] : src2[i1++];
    dest[id++] == min;
}
```

It is wrong, because if any of `src1` or `src2` is not taken, its index should not be incremented by 1. 

Here is a correct answer: 

```c
while (i1 < n && i2 < n) {
    int take1 = src1[i1] < src2[i2];	// take1 is either 1 or 0.
    int min = take1 ? src1[i1] : src2[i2];
    dest[id++] = min;
    i1 += take1; // If take1 is 1, increase i1.
    i2 += (1 - take1); 	// If take1 is 0, increase i2. 
}
```

### Practice Problem 5.9

```c
void copy_array(int *src, int *dest, int n)
{
    int i;
    for (i = 0; i < n; i++)
        dest[i] = src[i];
}
```

Note that `a[i]` is initialised as `i`. 

A. `a+1` is the `src` and `a` is the `dest`. Here is the diagram describing the copying process: 

<img src="note-images/1780891660509.png" alt="1780891660509" style="zoom:50%;" />

Apparently, there is not any dependency of data except for that each of elements of `src` should be read before it is overwritten. I think a compiler can perform *loop unrolling* for the loop.

The effect is that `a[i]` is set to `a[i+1]` for `0<= i <= 998`.

B. When `a` is the `src` and `a+1` is the `dest`, there will be dependency of data between successive iterations. The reason is that `a+1` will not be loaded until `a` is written into it; `a+2` won't be loaded until `a+1` is written into it. That dependency of data blocks that a compiler performs `loop` unrolling or parallelism. 

<img src="note-images/1780892927369.png" alt="1780892927369" style="zoom:50%;" />

The effect of passing this pair of parameters is that `a[i]` is set to 0, because the first element `a[0]=0`. 

C. See the explanation of B and C. 

D. If both `src` and `dest` are `a`, I think it will achieve high performance because there is no dependency of data between loops. As a result, loop unrolling can be performed, so does the parallelism. 

### Practice Problem 5.10

**The code in Figure 5.1**

```c
/* Compute prefix sum of vector a */
void psum1(float a[], float p[], long int n)
{
    long int i;
    p[0] = a[0];
    for (i = 1; i < n; i++) {
        p[i] = p[i-1] + a[i];
    }
}

void psum2(float a[], float p[], long int n)
{
    long int i;
    p[0] = a[0];
    for (i = 1; i < n-1; i+=2) {
        float mid_val = p[i-1] + a[i];
        p[i]   = mid_val;
        p[i+1] = mid_val + a[i+1];
    }
    /* For odd n, finish remaining element */
    if (i < n) {
        p[i] = p[i-1] + a[i];
    }
}
```

>  **Figure 5.1 Prefix-sum functions.** These provide examples for how we express program performance. 

**Here is the code of `combine4` in Figure 5.10.**

```c
/* Accumulate result in local variable */
void combine4(vec_ptr v, data_t *dest)
{
    long int i;
    long int length = vec_length(v);
    data_t *data = get_vec_start(v);
    data_t acc = IDENT;

    for (i = 0; i < length; i++) {
        acc = acc OP data[i];
    }
    *dest = acc;
}
```

>  **Figure 5.10 Accumulating result in temporary.** Holding the accumulated value in local variable acc (short for "accumulator") eliminates the need to retrieve it from memory and write back the updated value on every loop iteration.   

The assembly code of `combine4`.

```assembly
# combine4: data_t = float, OP = *
# i in %rdx, data in %rax, limit in %rbp, acc in %xmm0
1  .L488:                              loop:
2      mulss   (%rax,%rdx,4), %xmm0        Multiply acc by data[i]
3      addq    $1, %rdx                    Increment i
4      cmpq    %rdx, %rbp                  Compare limit:i
5      jg      .L488                       If >, goto loop
```

**Answer:** 

We can see that the `p[i]` on the current iteration is the `p[i-1]` on the next. 

### Practice Problem 5.11

```c
void psum1_opt(float a[], float p[], long int n)
{
    long int i;
    p[0] = a[0];
    int acc = p[0];
    for (i = 1; i < n; i++) {
        acc = acc + a[i];
    }
    p[i-1] = acc; 
}
```

My answer is different from that in the textbook, but it is correct. 

### Practice Problem 5.13

B. If the speedup is $5\over3$, the time should be the $3\over5$ of the old one. 

$25 \times {3\over5} = 15$. Since there are 1000 km where the speed limit is still 100 km/h, it needs 1000 / 100 = 10 hours. Thus, there are only 5 hours for the 1500 km of road, which means the speed is 1500 / 5 = 300 km/h. It is pretty fast for a truck. 

## Chapter 6

### Practice Problem 6.1

Do note that it asks to minimise the max(br, bc). As an illustration, to minimise max(16, 4), we need a sqaure: (8, 8). 

| Organisation | r    | c    | br   | bc   | max(br, bc) |
| ------------ | ---- | ---- | ---- | ---- | ----------- |
| 16 x 1       | 4    | 4    | 2    | 2    | 2           |
| 16 x 4       | 8    | 8    | 3    | 3    | 3           |
| 128 x 8      | 32   | 32   | 5    | 5    | 5           |
| 512 x 4      | 32   | 64   | 5    | 6    | 6           |
| 1024 x 4     | 64   | 64   | 6    | 6    | 6           |

My answer is wrong. The reason is that `16 x 1` is `d x w` in which `w` represents DRAM cells and can note be decomposed. 

The correct one is as follows: 

| Organisation | r    | c    | b_r  | b_c  | max(b_r, b_c) |
| ------------ | ---- | ---- | ---- | ---- | ------------- |
| 16 × 1       | 4    | 4    | 2    | 2    | 2             |
| 16 × 4       | 4    | 4    | 2    | 2    | 2             |
| 128 × 8      | 16   | 8    | 4    | 3    | 4             |
| 512 × 4      | 32   | 16   | 5    | 4    | 5             |
| 1024 × 4     | 32   | 32   | 5    | 5    | 5             |

