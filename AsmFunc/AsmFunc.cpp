// AsmFunc.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

//----------------------------------------------------------------------------
// in Visual Studio:
// - select project in the Solution Explorer;
// - from the top menu in Visual Studio select Project \ Build Customizations...
// - check the box next to "masm (Microsoft Macro Assembler)";
// - right click on the .asm file in the Solution Explorer and select "Properties";
// - in the left pane select "General";
// - in the right pane set "Item Type" to "Microsoft Macro Assembler"
//----------------------------------------------------------------------------

// vec_mult_add_loop_asm(result_ptr, increments, scalar, dimension);


#include <iostream>
#include <vector>
#include <intrin.h>

#include "..\Stopwatch\stopwatch.h"


extern "C"
void __vectorcall vec_fma_loop4(double* a, double scalar, double* b, int n);


void test2(int argc)
{
    int n = argc + 39; // 6 * 4 * 4

    int times = 20000000;
    int dim = (n*4*4); // dim = n*16
    std::vector<double> vector1(dim, 0), vector2(dim, 0);
    double scalar = 1.2;

    {
        for (int i = 0; i < dim; ++i)
        {
            vector1[i] = argc + i * 0.1;
            vector2[i] = i * 1.1;
        }

        microbenchmarking::stopwatch<> sw1;

        for (int repeat = 0; repeat < times; ++repeat)
			vec_fma_loop4(vector1.data(), scalar, vector2.data(), n); // for n > 40, dim > 640

        auto t1 = sw1.elapsed();

        double total = 0.0;
        for (int i = 0; i < dim; ++i)
        {
            total += vector2[i];
        }

        std::cout << total << " ";
        std::cout << "vec_fma_loop4: " << std::chrono::duration_cast<std::chrono::milliseconds>(t1).count() << " ms\n";
    }

    ///////////////////////////////////////////////

    {
        for (int i = 0; i < dim; ++i)
        {
            vector1[i] = argc + i * 0.1;
            vector2[i] = i * 1.1;
        }

        const auto scalar_256 = _mm256_set1_pd(scalar);
        auto a_256 = reinterpret_cast<__m256d const*>(vector1.data());
        auto b_256 = reinterpret_cast<__m256d*>(vector2.data());

        microbenchmarking::stopwatch<> sw2;

        for (int repeat = 0; repeat < times; ++repeat)
        {
            for (int i = 0; i < n*4; ) {
                // block of 16 : 4 AVX FMA operations on 4 doubles each
                b_256[i++] = _mm256_fmadd_pd(a_256[i], scalar_256, b_256[i]);
                b_256[i++] = _mm256_fmadd_pd(a_256[i], scalar_256, b_256[i]);
                b_256[i++] = _mm256_fmadd_pd(a_256[i], scalar_256, b_256[i]);
                b_256[i++] = _mm256_fmadd_pd(a_256[i], scalar_256, b_256[i]);
            }
        }

        auto t2 = sw2.elapsed();

        double total = 0.0;
        for (int i = 0; i < dim; ++i)
        {
            total += vector2[i];
        }

        std::cout << total << " ";
        std::cout << "unrolled factor 4 fma loop (" << n*4 << " blocks): " << std::chrono::duration_cast<std::chrono::milliseconds>(t2).count() << " ms\n";
    }

}


int __cdecl main(int argc, char* /*argv*/[])
{
    std::cout << "Asm Func Test\n";

    test2(argc);
	std::cout << "\n----------------------------------------------------\n";
    test2(argc);

    return 0;
}

