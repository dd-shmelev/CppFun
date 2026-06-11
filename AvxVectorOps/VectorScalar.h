#pragma once

int vsadd(double* dest, int n, const double* vect, double scalar);
int vsadd(double* dest, int n, const int* vect, double scalar);
int vsadd(int* dest, int n, const int* vect, int scalar);

int vssub(double* dest, int n, const double* vect, double scalar);
int vssub(double* dest, int n, const int* vect, double scalar);
int vssub(int* dest, int n, const int* vect, int scalar);

int vsmul(double* dest, int n, const double* vect, double scalar);
int vsmul(double* dest, int n, const int* vect, double scalar);
int vsmul(int* dest, int n, const int* vect, int scalar);

int vsdiv(double* dest, int n, const double* vect, double scalar);
int vsdiv(double* dest, int n, const int* vect, double scalar);
int vsdiv(double* dest, int n, const int* vect, int scalar);
