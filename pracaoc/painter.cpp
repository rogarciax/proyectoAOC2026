/***************************************************************************
 *   Copyright (C) 2026 by pilar                                           *
 *   pilarb@unex.es                                                        *
 *                                                                         *
 *   This program is free software; you can redistribute it and/or modify  *
 *   it under the terms of the GNU General Public License as published by  *
 *   the Free Software Foundation; either version 2 of the License, or     *
 *   (at your option) any later version.                                   *
 *                                                                         *
 *   This program is distributed in the hope that it will be useful,       *
 *   but WITHOUT ANY WARRANTY; without even the implied warranty of        *
 *   MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the         *
 *   GNU General Public License for more details.                          *
 *                                                                         *
 *   You should have received a copy of the GNU General Public License     *
 *   along with this program; if not, write to the                         *
 *   Free Software Foundation, Inc.,                                       *
 *   59 Temple Place - Suite 330, Boston, MA  02111-1307, USA.             *
 ***************************************************************************/

#include "painter.h"

#define WITH_SSE


void painter::borrar(uchar *img, uchar color) {
    asm volatile(
    "movq %[img], %%rdi;"    // dirImg = img;
    "movb %[color], %%al;"
    "movl $(640*480), %%ecx;"// nP = 640*480;
    "rep stosb"              // Bucle for

    :
    : [img]"m" (img), [color]"m" (color)
    : "%rdi", "%rax", "%rcx", "memory"
    );
}

void painter::modoLibre(uchar * img, int cI, int fI, int grosor, uchar color) {
    asm volatile(
    "mov %[img], %%rsi ;"
    "mov %[cI], %%ebx ;"
    "mov %[fI], %%eax ;"
    "mov %[grosor], %%ecx ;"
    "mov %[color], %%dl ;"
    "imul $640, %%eax ;"
    "add %%ebx, %%eax ;"
    "movsx %%eax, %%rax;"
    "add %%rax, %%rsi ;"
    "mov $0, %%eax	;"
"bModoLapizFilas:"
    "mov $0, %%rbx	;"
    "bModoLapizColumnas:"
        "mov %%dl, (%%rsi, %%rbx) ;"
        "inc %%rbx ;"
        "cmp %%ecx, %%ebx ;"
        "jl bModoLapizColumnas ;"
    "add $640, %%rsi ;"
    "inc %%eax ;"
    "cmp %%ecx, %%eax ;"
    "jl bModoLapizFilas ;"
    :
    : [img]"m" (img), [cI]"m" (cI), [fI]"m" (fI), [grosor]"m" (grosor), [color]"m" (color)
    : "%rax","%rbx", "%rcx", "%rdx", "%rsi", "memory"
    );
}


void painter::linea(uchar * img, int c1, int f1, int c2, int f2, int grosor, uchar color) {
    asm volatile(
    "movq %[img], %%rdi;"// dirImg = img;
    "movl %[c2], %%r8d;"
    "subl %[c1], %%r8d;" // dC = c2 - c1;
    "movl %[f2], %%r9d;"
    "subl %[f1], %%r9d;" // dF = f2 - f1;
    "cmpl %%r9d, %%r8d;"
    "jle higherThanLonger;"

"longerThanHigher:"      // if (dC > dF)
    "movl %[c1], %%ebx;" // c=c1;
    "colLoop:"
        "movl %%ebx, %%eax;" // f = c
        "subl %[c1], %%eax;" // f = c - c1
        "imull %%r9d;"       // f = (c - c1)*dF
        "idivl %%r8d;"       // f = ((c - c1)*dF)/dC
        "addl %[f1], %%eax;" // f = ((c - c1)*dF)/dC + f1;
        "movl %%eax, %%edx;"
        "imull $640, %%edx;" // offLinea = f*640
        "addl %%ebx, %%edx;" // offLinea = f*640 + c;
        "movsx %%edx, %%rdx;"
        "xorl %%ecx, %%ecx;" // g=0
        "movb %[color], %%r10b;"
        "colThicknessLoop:"
            "movb %%r10b, (%%rdi, %%rdx);"   // [dirImg + offLinea] = color;
            "addq $640, %%rdx;"              // offLinea = offLinea + 640;
            "addl $1, %%eax;"                // f++;

            "addl $1, %%ecx;"                // g++
            "cmpl %[grosor], %%ecx;"
            "jge colLoopCondCheck;"
            "cmpl $480, %%eax;"
            "jl colThicknessLoop;"            // g<grosor && f<480;
        "colLoopCondCheck:"
        "addl $1, %%ebx;"    // c++
        "cmpl %[c2], %%ebx;"
        "jl colLoop;"        // c<c2;
    "jmp endLine;"
"higherThanLonger:"      // if (dC <= dF)
    "testl %%r9d, %%r9d;"
    "jz endLine;" // Salta fuera del método para evitar divisiones entre 0.
    "movl %[f1], %%ebx;"     // f=f1;
    "rowLoop:"
        "movl %%ebx, %%eax;" // c = f
        "subl %[f1], %%eax;" // c = f - f1
        "imull %%r8d;"       // c = (f - f1)*dC
        "idivl %%r9d;"       // c = ((f - f1)*dC)/dF
        "addl %[c1], %%eax;" // c = ((f - f1)*dC)/dF + c1;
        "movl %%ebx, %%edx;"
        "imull $640, %%edx;" // offLinea = f*640
        "addl %%eax, %%edx;" // offLinea = f*640 + c;
        "movsx %%edx, %%rdx;"
        "xorl %%ecx, %%ecx;" // g=0
        "movb %[color], %%r10b;"
        "rowThicknessLoop:"
            "movb %%r10b, (%%rdi, %%rdx);" // [dirImg + offLinea] = color;
            "addq $1, %%rdx;"              // offLinea++
            "addl $1, %%eax;"              // c++;

            "addl $1, %%ecx;"              // g++
            "cmpl %[grosor], %%ecx;"
            "jge rowLoopCondCheck;"
            "cmpl $640, %%eax;"
            "jl rowThicknessLoop;"         // g<grosor && c<640
        "rowLoopCondCheck:"
        "addl $1, %%ebx;"    // f++
        "cmpl %[f2], %%ebx;"
        "jl rowLoop;"        // f<f2;
"endLine:"
    :
    : [img]"m" (img), [c1]"m" (c1), [f1]"m" (f1), [c2]"m" (c2), [f2]"m" (f2), [grosor]"m" (grosor), [color]"m" (color)
    : "%rax", "%rbx", "%rcx", "%rdx", "%r8", "%r9", "%r10", "memory"
    );
}

void painter::rectangulo(uchar * img, int c1, int f1, int c2, int f2, int grosor, uchar color) {
    asm volatile(
    "movq %[img], %%rdi;" // dirImg = img;
    "movl %[c1], %%ecx;"  // c=c1;
"loopCols:"
    "movl %[f1], %%edx;"  // offLinea = f1
    "imull $640, %%edx;"  // offLInea = f1*640
    "addl %%ecx, %%edx;"  // offLinea = f1*640 + c;
    "movsx %%edx, %%rdx;"
    "movb %[color], %%r8b;"
    "movl %[f1], %%eax;"  // f=f1;
    "movl %%eax, %%r9d;"  // f1
    "addl %[grosor], %%r9d;" // f1+grosor
    "loopUpperLine:"
        "movb %%r8b, (%%rdi, %%rdx);" // [dirImg+offLinea] = color;
        "addq $640, %%rdx;"           // offLinea = offLinea + 640;

        "addl $1, %%eax;"              // f++
        "cmpl %%r9d, %%eax;"
        "jge exitUpperLineLoop;"
        "cmpl $480, %%eax;"
        "jl loopUpperLine;"            // f<f1+grosor && f<480;
    "exitUpperLineLoop:"

    "movl %[f2], %%edx;"  // offLinea = f2
    "imull $640, %%edx;"  // offLinea = f2*640
    "addl %%ecx, %%edx;"  // offLinea = f2*640 + c;
    "movsx %%edx, %%rdx;"
    "movl %[f2], %%eax;"  // f=f2;
    "movl %%eax, %%r9d;"  // f2
    "addl %[grosor], %%r9d;"// f2+grosor
    "loopLowerLine:"
        "movb %%r8b, (%%rdi, %%rdx);"  // [dirImg+offLinea] = color;
        "addq $640, %%rdx;"            // offLinea = offLinea + 640;

        "addl $1, %%eax;"              // f++
        "cmpl %%r9d, %%eax;"           // f<f2+grosor
        "jge exitLoopLowerLine;"
        "cmpl $480, %%eax;"
        "jl loopLowerLine;"            // f<f2+grosor && f<480
    "exitLoopLowerLine:"

    "addl $1, %%ecx;"    // c++
    "cmpl %[c2], %%ecx;"
    "jle loopCols;"      // c<=c2;

    "movl %[f1], %%ecx;" // f=f1
"loopRows:"
    "cmpl $480, %%ecx;"
    "jge endRect;"
    "movl %%ecx, %%edx;" // offLine = f
    "imull $640, %%edx;" // offLine = f*640
    "movl %%edx, %%r10d;"
    "addl %[c1], %%edx;" // offLine = f*640 + c1;
    "movsx %%edx, %%rdx;"
    "movb %[color], %%r8b;"
    "movl %[c1], %%eax;" // c=c1
    "movl %%eax, %%r9d;" // c1
    "addl %[grosor], %%r9d;"// c1+grosor
    "loopLeftSide:"
        "movb %%r8b, (%%rdi, %%rdx);" // [dirImg+offLinea] = color;
        "addq $1, %%rdx;"             // offLinea++;

        "addl $1, %%eax;"             // c++
        "cmpl %%r9d, %%eax;"
        "jge exitLoopLeftSide;"
        "cmpl $640, %%eax;"
        "jl loopLeftSide;"            // c<c1+grosor && c<640;
    "exitLoopLeftSide:"

    "addl %[c2], %%r10d;"     // offLinea = f*640 + c2;
    "movl %%r10d, %%edx;"
    "movsx %%edx, %%rdx;"
    "movl %[c2], %%eax;"      // c=c2
    "movl %%eax, %%r9d;"      // c2
    "addl %[grosor], %%r9d;"  // c2+grosor
    "loopRightSide:"
        "movb %%r8b, (%%rdi, %%rdx);" // [dirImg+offLinea] = color;
        "addq $1, %%rdx;"             // offLinea++;

        "addl $1, %%eax;"             // c++
        "cmpl %%r9d, %%eax;"
        "jge exitLoopRightSide;"
        "cmpl $640, %%eax;"
        "jl loopRightSide;"           // c<c2+grosor && c<640
    "exitLoopRightSide:"
    "addl $1, %%ecx;"         // f++
    "movl %[f2], %%r9d;"      // f2
    "addl %[grosor], %%r9d;"  // f2+grosor
    "cmpl %%r9d, %%ecx;"
    "jl loopRows;"            // f<f2+grosor;
"endRect:"
    :
    : [img]"m" (img), [c1]"m" (c1), [f1]"m" (f1), [c2]"m" (c2), [f2]"m" (f2), [grosor]"m" (grosor), [color]"m" (color)
    : "%rax", "%rbx", "%rcx", "%rdx", "%r8", "%r9", "%r10", "memory"
    );
}


void painter::circulo(uchar * img, int c_c, int f_c, int r, int grosor, uchar color) {
    asm volatile(
    "movq %[img], %%rdi;"     // dirImg = img;
    "movl %[f_c], %%r8d;"     // fI = f_c
    "movl %%r8d, %%r9d;"      // fF = f_c
    "movl %[c_c], %%r10d;"    // cI = c_c
    "movl %%r10d, %%r11d;"    // cF = c_c
    "movl %[r], %%eax;"
    "subl %%eax, %%r8d;"      // fI = f_c - r;
    "addl %%eax, %%r9d;"      // fF = f_c + r;
    "subl %%eax, %%r10d;"     // cI = c_c - r;
    "addl %%eax, %%r11d;"     // cF = c_c + r;
    "movl %%eax, %%r12d;"     // r2 = r
    "imull %%r12d, %%r12d;"   // r2 = r*r;
    "movl %%eax, %%r13d;"     // rg2 = r
    "subl %[grosor], %%r13d;" // rg2 = r-grosor
    "imull %%r13d, %%r13d;"   // rg2 = (r-grosor)*(r-gorsor);
    "movb %[color], %%r14b;"
    "movl %%r8d, %%eax;"      // f=fI;
"rowsLoop:"
    "movl %%r10d, %%ebx;"    // c=cI;
    "colsLoop:"
        "movl %%ebx, %%ecx;"    // d2(1) = c
        "movl %%eax, %%edx;"    // d2(2) = f
        "subl %[c_c], %%ecx;"   // d1(1) = c-c_c
        "imull %%ecx, %%ecx;"   // d1(1) = (c-c_c)*(c-c_c)
        "subl %[f_c], %%edx;"   // d2(2) = f-f_c
        "imull %%edx, %%edx;"   // d2(2) = (f-f_c)*(f-f_c)
        "addl %%edx, %%ecx;"    // d2 = (c-c_c)*(c-c_c) + (f-f_c)*(f-f_c);
        "cmpl %%r12d, %%ecx;"
        "jg exitColsLoop;"
        "cmpl %%r13d, %%ecx;"
        "jl exitColsLoop;"      // d2<=r2 && d2>=rg2
        "movl %%eax, %%edx;"    // offCirculo = f
        "imull $640, %%edx;"    // offCirculo = f*640
        "addl %%ebx, %%edx;"    // offCirculo = f*640 + c;
        "movsx %%edx, %%rdx;"
        "movb %%r14b, (%%rdi, %%rdx);" // [dirImg+offCirculo] = color;
        "exitColsLoop:"
        "addl $1, %%ebx;"       // c++
        "cmpl %%r11d, %%ebx;"
        "jle colsLoop;"         // c<=cF;
    "addl $1, %%eax;"       // f++
    "cmpl %%r9d, %%eax;"
    "jle rowsLoop;"         // f<=fF;

    :
    : [img]"m" (img), [c_c]"m" (c_c), [f_c]"m" (f_c), [r]"m" (r), [grosor]"m" (grosor), [color]"m" (color)
    : "%rax", "%rbx", "%rcx", "%rdx", "%r8", "%r9", "%r10", "%r11", "%r12", "%r13", "%r14", "memory"
    );
}


void painter::rellenar(uchar * img, int c, int f, uchar color) {
    asm volatile(
    "movq %[img], %%rdi;" // dirImg = img;
    "movl %[f], %%r9d;"
    "movl %%r9d, %%edx;" // offPixel = f
    "imull $640, %%edx;" // offPixel = f*640
    "movl %[c], %%r8d;"
    "addl %%r8d, %%edx;" // offPixel = f*640 + c;
    "movsx %%edx, %%rdx;"
    "movb (%%rdi, %%rdx), %%bl;" // colorAct = [dirImg+offPixel];
    "movb %[color], %%r10b;"
    "cmpb %%r10b, %%bl;"
    "je endFill;"

    "call floodFill;"
    "jmp endFill;"

// dirImg = rdi, color = r10b, c = r8d, f = r9d
"floodFill:"
    "pushq %%rbp;"
    "movq %%rsp, %%rbp;"
    "subq $16, %%rsp;"

    "movl %%r9d, %%edx;" // offPixel = f
    "imull $640, %%edx;" // offPixel = f*640
    "addl %%r8d, %%edx;" // offPixel = f*640 + c
    "movsx %%edx, %%rdx;"
    "movq %%rdx, -8(%%rbp);"
    "movb (%%rdi, %%rdx), %%bl;" // colorAct = [dirImg+offPixel];
    "movb %%bl, -16(%%rbp);"
    "movb %%r10b, (%%rdi, %%rdx);" // [dirImg+offPixel] = color;

    "topNeighbor:"
        "cmpl $0, %%r9d;"
        "jle leftNeighbor;"
        "movb -16(%%rbp), %%bl;"
        "movq -8(%%rbp), %%rdx;"
        "cmpb -640(%%rdi, %%rdx), %%bl;"
        "jne leftNeighbor;"
        // if (f>0 && [dirImg+offPixel-640]==colorAct)

        "decl %%r9d;" // f--;
        "call floodFill;" // rellenar_recursivo(dirImg, c, f, colorAct);
        "incl %%r9d;" // f++;

    "leftNeighbor:"
        "cmpl $0, %%r8d;"
        "jle rightNeighbor;"
        "movb -16(%%rbp), %%bl;"
        "movq -8(%%rbp), %%rdx;"
        "cmpb -1(%%rdi, %%rdx), %%bl;"
        "jne rightNeighbor;"
        // if (c>0 && [dirImg+offPixel-1]==colorAct)

        "decl %%r8d;" // c--;
        "call floodFill;" // rellenar_recursivo(dirImg, c, f, colorAct);
        "incl %%r8d;" // c++;

    "rightNeighbor:"
        "cmpl $640, %%r8d;"
        "jge bottomNeighbor;"
        "movb -16(%%rbp), %%bl;"
        "movq -8(%%rbp), %%rdx;"
        "cmpb 1(%%rdi, %%rdx), %%bl;"
        "jne bottomNeighbor;"
        // if (c<639 && [dirImg+offPixel+1]==colorAct)

        "incl %%r8d;" // c++;
        "call floodFill;" // rellenar_recursivo(dirImg, c, f, colorAct);
        "decl %%r8d;" // c--;

    "bottomNeighbor:"
        "cmpl $480, %%r9d;"
        "jge endFloodFill;"
        "movb -16(%%rbp), %%bl;"
        "movq -8(%%rbp), %%rdx;"
        "cmpb 640(%%rdi, %%rdx), %%bl;"
        "jne endFloodFill;"
        // if (f<479 && [dirImg+offPixel+640]==colorAct)

        "incl %%r9d;" // f++;
        "call floodFill;" // rellenar_recursivo(dirImg, c, f, colorAct);
        "decl %%r9d;" // f--;

    "endFloodFill:"
        "leave;"
        "ret;" // return from the recursive function

"endFill:"
    :
    : [img]"m" (img), [c]"m" (c), [f]"m" (f), [color]"m" (color)
    : "%rbx", "%rdx", "%rdi", "%r8", "%r9", "%r10", "memory"
    );
}



void painter::copiar(uchar * img, uchar * buffer, int c, int f, int w, int h) {
#ifndef WITH_SSE
    asm volatile(
    "movq %[img], %%rsi;" // dirImg = img;
    "movl %[f], %%eax;"
    "imull $640, %%eax;"
    "movsx %%eax, %%rax;"
    "addq %%rax, %%rsi;" // dirImg = dirImg + f*640;
    "movq %[buffer], %%rdi;" // dirBuffer = buffer;

    "xorl %%ecx, %%ecx;" // cF = 0;
"copyRowsLoop:"
    "movl %[c], %%eax;" // offC = c;
    "movsx %%eax, %%rax;"

    "xorl %%edx, %%edx;" // cC = 0;
    "copyColsLoop:"
        "movb (%%rsi, %%rax), %%bl;"
        "movb %%bl, (%%rdi);" // [dirBuffer] = [dirImg+offC];
        "incq %%rdi;" // dirBuffer++;
        "incq %%rax;" // offC++;

        "condCopyColsLoop:"
        "incl %%edx;" // cC++
        "cmpl %[w], %%edx;"
        "jl copyColsLoop;" // cC<w;

    "addq $640, %%rsi;" // dirImg = dirImg + 640

    "condCopyRowsLoop:"
    "incl %%ecx;" // cF++
    "cmpl %[h], %%ecx;"
    "jl copyRowsLoop;" // cF<h;

    :
    : [img]"m" (img), [buffer]"m" (buffer), [c]"m" (c), [f]"m" (f), [w]"m" (w), [h]"m" (h)
    : "%rax", "%rbx", "%rcx", "%rdx", "%rsi", "%rdi", "memory"
    );
#else
    asm volatile(
    "movq %[img], %%rsi;" // dirImg = img;
    "movl %[f], %%eax;"
    "imull $640, %%eax;"
    "movsx %%eax, %%rax;"
    "addq %%rax, %%rsi;" // dirImg = dirImg + f*640;
    "movq %[buffer], %%rdi;" // dirBuffer = buffer;

    "movl %[w], %%eax;"
    "cltd;"
    "movl $16, %%ebx;"
    "idivl %%ebx;" // eax = n iteraciones vectoriales
                   // edx = n iteraciones secuenciales
    "movl %%edx, %%r9d;"
    "movl %%eax, %%r8d;"
    "movsx %%r8d, %%r8;"

    "xorl %%eax, %%eax;" // cF=0;
"copyRowsLoop:"
    "movl %[c], %%ebx;"
    "movsx %%ebx, %%rbx;"
    "movq %%r8, %%rcx;"

    "copyColsVecLoop:"
        "movdqu (%%rsi, %%rbx), %%xmm0;"
        "movdqu %%xmm0, (%%rdi);" // [dirBuffer] = [dirImg+offC];
        "addq $16, %%rdi;" // dirBuffer++;
        "addq $16, %%rbx;" // offC++;
        "loop copyColsVecLoop;"

    "xorl %%edx, %%edx;"
    "copyColsSeqLoop:"
        "movb (%%rsi, %%rbx), %%r10b;"
        "movb %%r10b, (%%rdi);" // [dirBuffer] = [dirImg+offC];
        "incq %%rdi;" // dirBuffer++;
        "incq %%rbx;" // offC++;

        "condCopyColsSeqLoop:"
        "incl %%edx;" // cC++
        "cmpl %%r9d, %%edx;"
        "jl copyColsSeqLoop;" // cC<w;

    "addq $640, %%rsi;" // dirImg = dirImg + 640

    "condCopyRowsLoop:"
    "incl %%eax;" // cF++
    "cmpl %[h], %%eax;"
    "jl copyRowsLoop;" // cF<h;

    :
    : [img]"m" (img), [buffer]"m" (buffer), [c]"m" (c), [f]"m" (f), [w]"m" (w), [h]"m" (h)
    : "%rax", "%rbx", "%rbx", "%rdx", "%r8", "%r9", "%r10", "memory"
    );
#endif
}

void painter::cortar(uchar * img, uchar * buffer, int c, int f, int w, int h, uchar cFondo) {
#ifndef WITH_SSE
    asm volatile(
    "movq %[img], %%rsi;" // dirImg = img;
    "movl %[f], %%eax;"
    "imull $640, %%eax;"
    "movsx %%eax, %%rax;"
    "addq %%rax, %%rsi;" // dirImg = dirImg + f*640;
    "movq %[buffer], %%rdi;" // dirBuffer = buffer;

    "xorl %%ecx, %%ecx;" // cF = 0;
"cutRowsLoop:"
    "movl %[c], %%eax;" // offC = c;
    "movsx %%eax, %%rax;"

    "xorl %%edx, %%edx;" // cC = 0;
    "cutColsLoop:"
        "movb (%%rsi, %%rax), %%bl;"
        "movb %%bl, (%%rdi);" // [dirBuffer] = [dirImg+offC];
        "movb %[cFondo], %%bl;"
        "movb %%bl, (%%rsi, %%rax);" // [dirImg+offC] = cFondo;
        "incq %%rdi;" // dirBuffer++;
        "incq %%rax;" // offC++;

        "condCutColsLoop:"
        "incl %%edx;" // cC++
        "cmpl %[w], %%edx;"
        "jl cutColsLoop;" // cC<w;

    "addq $640, %%rsi;" // dirImg = dirImg + 640

    "condCutRowsLoop:"
    "incl %%ecx;" // cF++
    "cmpl %[h], %%ecx;"
    "jl cutRowsLoop;" // cF<h;

    :
    : [img]"m" (img), [buffer]"m" (buffer), [c]"m" (c), [f]"m" (f), [w]"m" (w), [h]"m" (h), [cFondo]"m" (cFondo)
    : "%rax", "%rbx", "%rcx", "%rdx", "%rsi", "%rdi", "memory"

    );
#else
    asm volatile(
    "movq %[img], %%rsi;" // dirImg = img;
    "movl %[f], %%eax;"
    "imull $640, %%eax;"
    "movsx %%eax, %%rax;"
    "addq %%rax, %%rsi;" // dirImg = dirImg + f*640;
    "movq %[buffer], %%rdi;" // dirBuffer = buffer;

    "movl %[w], %%eax;"
    "cltd;"
    "movl $16, %%ebx;"
    "idivl %%ebx;" // eax = n iteraciones vectoriales
                   // edx = n iteraciones secuenciales
    "movl %%edx, %%r9d;"
    "movl %%eax, %%r8d;"
    "movsx %%r8d, %%r8;"

    "movl %[cFondo], %%r10d;"
    "movl %%r10d, %%r11d;" // cFondo
    "shll $8, %%r11d;"
    "addl %%r10d, %%r11d;"
    "shll $8, %%r11d;"
    "addl %%r10d, %%r11d;" //          <------------------4B------------------>
    "shll $8, %%r11d;"     //          <-- 1B --><-- 1B --><-- 1B --><-- 1B -->
    "addl %%r10d, %%r11d;" // %r11d <- [ cFondo ][ cFondo ][ cFondo ][ cFondo ]
    "pinsrd $0, %%r11d, %%xmm0;"
    "pshufd $0, %%xmm0, %%xmm0;"
    "movb %[cFondo], %%r11b;"

    "xorl %%eax, %%eax;" // cF=0;
"cutRowsLoop:"
    "movl %[c], %%ebx;"
    "movsx %%ebx, %%rbx;"
    "movq %%r8, %%rcx;"
    "cutColsVecLoop:"
        "movdqu (%%rsi, %%rbx), %%xmm1;"
        "movdqu %%xmm1, (%%rdi);" // [dirBuffer] = [dirImg+offC];
        "movdqu %%xmm0, (%%rsi, %%rbx);" // [dirImg+offC] = cFondo;
        "addq $16, %%rdi;" // dirBuffer++;
        "addq $16, %%rbx;" // offC++;
        "loop cutColsVecLoop;"

    "xorl %%edx, %%edx;"
    "cutColsSeqLoop:"
        "movb (%%rsi, %%rbx), %%r10b;"
        "movb %%r10b, (%%rdi);" // [dirBuffer] = [dirImg+offC];
        "movb %%r11b, (%%rsi, %%rbx);" // [dirImg+offC] = cFondo;
        "incq %%rdi;" // dirBuffer++;
        "incq %%rbx;" // offC++;

        "condCutColsSeqLoop:"
        "incl %%edx;" // cC++
        "cmpl %%r9d, %%edx;"
        "jl cutColsSeqLoop;" // cC<w;

    "addq $640, %%rsi;" // dirImg = dirImg + 640

    "condCutRowsLoop:"
    "incl %%eax;" // cF++
    "cmpl %[h], %%eax;"
    "jl cutRowsLoop;" // cF<h;

    :
    : [img]"m" (img), [buffer]"m" (buffer), [c]"m" (c), [f]"m" (f), [w]"m" (w), [h]"m" (h), [cFondo]"m" (cFondo)
    : "%rax", "%rbx", "%rbx", "%rdx", "%r8", "%r9", "%r10", "%r11", "memory"
    );
#endif
}

void painter::pegar(uchar * img, uchar * buffer, int c, int f, int w, int h) {
#ifndef WITH_SSE
    asm volatile(
    "movq %[img], %%rdi;" // dirImg = img;
    "movl %[f], %%eax;"
    "imull $640, %%eax;"
    "movsx %%eax, %%rax;"
    "addq %%rax, %%rdi;" // dirImg = dirImg + f*640;
    "movq %[buffer], %%rsi;" // dirBuffer = buffer;

    "movl %[h], %%r8d;" // hMax = h;
    "movl %[f], %%eax;" // f
    "addl %%r8d, %%eax;" // f+hMax
    "cmpl $480, %%eax;"
    "jle ifNotHOF;" // if (f+hMax)>480
    "movl $480, %%r8d;"
    "subl %[f], %%r8d;" // hMax = 480-f;
"ifNotHOF:"
    "movl %[w], %%r9d;" // wMax = w;
    "movl %[c], %%eax;" // c
    "addl %%r9d, %%eax;" // c+wMax
    "cmpl $640, %%eax;"
    "jle ifNotVOF;" // if (c+wMax)>640
    "movl $640, %%r9d;"
    "subl %[c], %%r9d;" // wMax = 640-c;
"ifNotVOF:"
    "movl %[w], %%r10d;" // addBuffer = w
    "subl %%r9d, %%r10d;" // addBuffer = w-wMax;
    "movsx %%r10d, %%r10;"

    "xorl %%ecx, %%ecx;" // cF = 0;
"pasteRowsLoop:"
    "movl %[c], %%eax;" // offC = c;
    "movsx %%eax, %%rax;"

    "xorl %%edx, %%edx;" // cC = 0;
    "pasteColsLoop:"
        "movb (%%rsi), %%bl;"
        "movb %%bl, (%%rdi, %%rax);" // [dirImg+offC] = [dirBuffer];
        "incq %%rsi;" // dirBuffer++;
        "incq %%rax;" // offC++;

        "condPasteColsLoop:"
        "incl %%edx;" // cC++
        "cmpl %%r9d, %%edx;"
        "jl pasteColsLoop;" // cC<wMax;

    "addq %%r10, %%rsi;" // dirBuffer = dirBuffer + addBuffer;
    "addq $640, %%rdi;" // dirImg = dirImg + 640

    "condPasteRowsLoop:"
    "incl %%ecx;" // cF++
    "cmpl %%r8d, %%ecx;"
    "jl pasteRowsLoop;" // cF<hMax;

    :
    : [img]"m" (img), [buffer]"m" (buffer), [c]"m" (c), [f]"m" (f), [w]"m" (w), [h]"m" (h)
    : "%rax", "%rbx", "%rcx", "%rdx", "%rsi", "%rdi", "%r8", "%r9", "%r10", "memory"
    );
#else
    asm volatile(
    "movq %[img], %%rdi;" // dirImg = img;
    "movl %[f], %%eax;"
    "imull $640, %%eax;"
    "movsx %%eax, %%rax;"
    "addq %%rax, %%rdi;" // dirImg = dirImg + f*640;
    "movq %[buffer], %%rsi;" // dirBuffer = buffer;

    "movl %[h], %%r8d;" // hMax = h;
    "movl %[f], %%eax;" // f
    "addl %%r8d, %%eax;" // f+hMax
    "cmpl $480, %%eax;"
    "jle ifNotHOF;" // if (f+hMax)>480
    "movl $480, %%r8d;"
    "subl %[f], %%r8d;" // hMax = 480-f;
"ifNotHOF:"
    "movl %[w], %%r9d;" // wMax = w;
    "movl %[c], %%eax;" // c
    "addl %%r9d, %%eax;" // c+wMax
    "cmpl $640, %%eax;"
    "jle ifNotVOF;" // if (c+wMax)>640
    "movl $640, %%r9d;"
    "subl %[c], %%r9d;" // wMax = 640-c;
"ifNotVOF:"
    "movl %[w], %%r10d;" // addBuffer = w
    "subl %%r9d, %%r10d;" // addBuffer = w-wMax;
    "movsx %%r10d, %%r10;"

    "movl %%r9d, %%eax;"
    "cltd;"
    "movl $16, %%ebx;"
    "idivl %%ebx;" // eax = n iteraciones vectoriales
                   // edx = n iteraciones secuenciales
    "movl %%eax, %%r9d;"
    "movsx %%r9d, %%r9;"
    "movl %%edx, %%r11d;"

    "xorl %%eax, %%eax;" // cF = 0;
"pasteRowsLoop:"
    "movl %[c], %%ebx;" // offC = c;
    "movsx %%ebx, %%rbx;"
    "movq %%r9, %%rcx;"

    "pasteVecColsLoop:"
        "movdqu (%%rsi), %%xmm0;"
        "movdqu %%xmm0, (%%rdi, %%rbx);" // [dirImg+offC] = [dirBuffer];
        "addq $16, %%rsi;" // dirBuffer++;
        "addq $16, %%rbx;" // offC++;
        "loop pasteVecColsLoop;" // cC<(wMax - seqIters)

    "xorl %%edx, %%edx;" // cC = 0;
    "pasteSeqColsLoop:"
        "movb (%%rsi), %%r12b;"
        "movb %%r12b, (%%rdi, %%rbx);" // [dirImg+offC] = [dirBuffer];
        "incq %%rsi;" // dirBuffer++;
        "incq %%rbx;" // offC++;

        "condPasteColsLoop:"
        "incl %%edx;" // cC++
        "cmpl %%r11d, %%edx;"
        "jl pasteSeqColsLoop;" // cC<(wMax - 16*vecIters);

    "addq %%r10, %%rsi;" // dirBuffer = dirBuffer + addBuffer;
    "addq $640, %%rdi;" // dirImg = dirImg + 640

    "condPasteRowsLoop:"
    "incl %%eax;" // cF++
    "cmpl %%r8d, %%eax;"
    "jl pasteRowsLoop;" // cF<hMax;

    :
    : [img]"m" (img), [buffer]"m" (buffer), [c]"m" (c), [f]"m" (f), [w]"m" (w), [h]"m" (h)
    : "%rax", "%rbx", "%rcx", "%rdx", "%rsi", "%rdi", "%r8", "%r9", "%r10", "%r11", "%r12", "memory"
    );
#endif
}

void painter::pegarEspecial(uchar * img, uchar * buffer, int c, int f, int w, int h, uchar color) {
#ifndef WITH_SSE
    asm volatile(
    "movq %[img], %%rdi;" // dirImg = img;
    "movl %[f], %%eax;"
    "imull $640, %%eax;"
    "movsx %%eax, %%rax;"
    "addq %%rax, %%rdi;" // dirImg = dirImg + f*640;
    "movq %[buffer], %%rsi;" // dirBuffer = buffer;

    "movl %[h], %%r8d;" // hMax = h;
    "movl %[f], %%eax;" // f
    "addl %%r8d, %%eax;" // f+hMax
    "cmpl $480, %%eax;"
    "jle ifNotEHOF;" // if (f+hMax)>480
    "movl $480, %%r8d;"
    "subl %[f], %%r8d;" // hMax = 480-f;
"ifNotEHOF:"
    "movl %[w], %%r9d;" // wMax = w;
    "movl %[c], %%eax;" // c
    "addl %%r9d, %%eax;" // c+wMax
    "cmpl $640, %%eax;"
    "jle ifNotEVOF;" // if (c+wMax)>640
    "movl $640, %%r9d;"
    "subl %[c], %%r9d;" // wMax = 640-c;
"ifNotEVOF:"
    "movl %[w], %%r10d;" // addBuffer = w
    "subl %%r9d, %%r10d;" // addBuffer = w-wMax;
    "movsx %%r10d, %%r10;"

    "xorl %%ecx, %%ecx;" // cF = 0;
"epasteRowsLoop:"
    "movl %[c], %%eax;" // offC = c;
    "movsx %%eax, %%rax;"

    "xorl %%edx, %%edx;" // cC = 0;
    "epasteColsLoop:"
        "movb (%%rsi), %%bl;"
        "cmpb %[color], %%bl;"
        "je ifColEq;" // if ([dirBuffer]!=color)
        "movb %%bl, (%%rdi, %%rax);" // [dirImg+offC] = [dirBuffer];

        "ifColEq:"
        "incq %%rsi;" // dirBuffer++;
        "incq %%rax;" // offC++;

        "condEpasteColsLoop:"
        "incl %%edx;" // cC++
        "cmpl %%r9d, %%edx;"
        "jl epasteColsLoop;" // cC<wMax;

    "addq %%r10, %%rsi;" // dirBuffer = dirBuffer + addBuffer;
    "addq $640, %%rdi;" // dirImg = dirImg + 640

    "condEpasteRowsLoop:"
    "incl %%ecx;" // cF++
    "cmpl %%r8d, %%ecx;"
    "jl epasteRowsLoop;" // cF<hMax;

    :
    : [img]"m" (img), [buffer]"m" (buffer), [c]"m" (c), [f]"m" (f), [w]"m" (w), [h]"m" (h), [color]"m" (color)
    : "%rax", "%rbx", "%rcx", "%rdx", "%rsi", "%rdi", "%r8", "%r9", "%r10", "memory"
    );
#else
    asm volatile(
    "movq %[img], %%rdi;" // dirImg = img;
    "movl %[f], %%eax;"
    "imull $640, %%eax;"
    "movsx %%eax, %%rax;"
    "addq %%rax, %%rdi;" // dirImg = dirImg + f*640;
    "movq %[buffer], %%rsi;" // dirBuffer = buffer;

    "movl %[h], %%r8d;" // hMax = h;
    "movl %[f], %%eax;" // f
    "addl %%r8d, %%eax;" // f+hMax
    "cmpl $480, %%eax;"
    "jle ifNotEHOF;" // if (f+hMax)>480
    "movl $480, %%r8d;"
    "subl %[f], %%r8d;" // hMax = 480-f;
"ifNotEHOF:"
    "movl %[w], %%r9d;" // wMax = w;
    "movl %[c], %%eax;" // c
    "addl %%r9d, %%eax;" // c+wMax
    "cmpl $640, %%eax;"
    "jle ifNotEVOF;" // if (c+wMax)>640
    "movl $640, %%r9d;"
    "subl %[c], %%r9d;" // wMax = 640-c;
"ifNotEVOF:"
    "movl %[w], %%r10d;" // addBuffer = w
    "subl %%r9d, %%r10d;" // addBuffer = w-wMax;
    "movsx %%r10d, %%r10;"

    "movl %[color], %%r11d;" // color
    "movl %%r11d, %%r12d;"
    "shll $8, %%r12d;"
    "addl %%r11d, %%r12d;"
    "shll $8, %%r12d;"
    "addl %%r11d, %%r12d;" //          <----------------4B---------------->
    "shll $8, %%r12d;"     //          <---1B--><-- 1B--><---1B--><---1B-->
    "addl %%r11d, %%r12d;" // %r11d <- [ color ][ color ][ color ][ color ]
    "pinsrd $0, %%r12d, %%xmm0;"
    "pshufd $0, %%xmm0, %%xmm0;"

    "movl %%r9d, %%eax;"
    "cltd;"
    "movl $16, %%ebx;"
    "idivl %%ebx;" // eax = n iteraciones vectoriales
                   // edx = n iteraciones secuenciales
    "movl %%eax, %%r9d;"
    "movsx %%r9d, %%r9;"
    "movl %%edx, %%r11d;"

    "xorl %%eax, %%eax;" // cF = 0;
"epasteRowsLoop:"
    "movl %[c], %%ebx;" // offC = c;
    "movsx %%ebx, %%rbx;"
    "movq %%r9, %%rcx;"

    "epasteVecColsLoop:"
        "movdqu (%%rsi), %%xmm1;"
        "movdqu %%xmm1, %%xmm2;"
        "pcmpeqb %%xmm0, %%xmm2;" // %xmm2 <- if ([dirBuffer]==color) -1,
                                  //          else 0
        "movdqu %%xmm2, %%xmm3;"
        "movdqu (%%rdi, %%rbx), %%xmm4;"
        "pand %%xmm4, %%xmm3;" // %xmm3 <- if ([dirBuffer]==color) [dirImg+offC],
                               //          else 0
        "pandn %%xmm1, %%xmm2;" // %xmm2 <- if ([dirBuffer]==color) 0,
                                //          else [dirBuffer]
        "por %%xmm3, %%xmm2;" // %xmm2 <- if ([dirBuffer]==color) [dirImg+offC],
                              //          else [dirBuffer]
        "movdqu %%xmm2, (%%rdi, %%rbx);" // [dirImg+offC] = [dirBuffer];
        "addq $16, %%rsi;" // dirBuffer++;
        "addq $16, %%rbx;" // offC++;
        "loop epasteVecColsLoop;" // cC<(wMax - seqIters)

    "xorl %%edx, %%edx;" // cC = 0;
    "epasteSeqColsLoop:"
        "movb (%%rsi), %%r12b;"
        "cmpb %[color], %%r12b;"
        "je ifColEq;" // if ([dirBuffer]!=color)
        "movb %%r12b, (%%rdi, %%rbx);" // [dirImg+offC] = [dirBuffer];

        "ifColEq:"
        "incq %%rsi;" // dirBuffer++;
        "incq %%rbx;" // offC++;

        "condEpasteColsLoop:"
        "incl %%edx;" // cC++
        "cmpl %%r11d, %%edx;"
        "jl epasteSeqColsLoop;" // cC<(wMax - 16*vecIters);

    "addq %%r10, %%rsi;" // dirBuffer = dirBuffer + addBuffer;
    "addq $640, %%rdi;" // dirImg = dirImg + 640

    "condEpasteRowsLoop:"
    "incl %%eax;" // cF++
    "cmpl %%r8d, %%eax;"
    "jl epasteRowsLoop;" // cF<hMax;

    :
    : [img]"m" (img), [buffer]"m" (buffer), [c]"m" (c), [f]"m" (f), [w]"m" (w), [h]"m" (h), [color]"m" (color)
    : "%rax", "%rbx", "%rcx", "%rdx", "%rsi", "%rdi", "%r8", "%r9", "%r10", "%r11", "%r12", "memory"

    );
#endif
}
