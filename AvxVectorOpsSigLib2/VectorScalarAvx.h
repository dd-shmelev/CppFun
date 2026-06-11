#pragma once

int vsadd_avx(double* dest, int n, const double* vect, double scalar);
int vsadd_avx(double* dest, int n, const int* vect, double scalar);
int vsadd_sse2(int* dest, int n, const int* vect, int scalar);
int vsadd_avx2(int* dest, int n, const int* vect, int scalar);

int vssub_avx(double* dest, int n, const double* vect, double scalar);
int vssub_avx(double* dest, int n, const int* vect, double scalar);
int vssub_sse2(int* dest, int n, const int* vect, int scalar);
int vssub_avx2(int* dest, int n, const int* vect, int scalar);

int vsmul_avx(double* dest, int n, const double* vect, double scalar);
int vsmul_avx(double* dest, int n, const int* vect, double scalar);
//int vsmul_sse2(int* dest, int n, const int* vect, int scalar);
int vsmul_avx2(int* dest, int n, const int* vect, int scalar);

int vsdiv_avx(double* dest, int n, const double* vect, double scalar);
int vsdiv_avx(double* dest, int n, const int* vect, double scalar);
//int vsdiv_avx(double* dest, int n, const int* vect, int scalar);
