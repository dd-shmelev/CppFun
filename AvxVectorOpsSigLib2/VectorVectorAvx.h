#pragma once

int vadd_avx(double* dest, int n, double** doubles, int nd, int** ints, int ni, bool intsFirst);
int vsub_avx(double* dest, int n, double** doubles, int nd, int** ints, int ni, bool intsFirst);
int vmul_avx(double* dest, int n, double** doubles, int nd, int** ints, int ni, bool intsFirst);
int vdiv_avx(double* dest, int n, double** doubles, int nd, int** ints, int ni, bool intsFirst);
