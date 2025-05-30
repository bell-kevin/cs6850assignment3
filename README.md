<a name="readme-top"></a>

# Step 8 Output:

# Step 7 Output:

kb24850@morpheus:~/cs6850-sum25$ g++ -std=c++17 -mavx512f -O3 bitonic_sort_avx512.cpp -o bitonic_sort_avx512.x

kb24850@morpheus:~/cs6850-sum25$ ./bitonic_sort_avx512.x

Blockwise Merge Sort (AVX-512 block sort, scalar merge) SUCCESS

Blockwise Merge Sort Time: 8 ms

std::stable_sort Time: 4 ms

kb24850@morpheus:~/cs6850-sum25$ 

# Step 6 Output:

kb24850@morpheus:~/cs6850-sum25$ g++ -std=c++17 -mavx512f -O3 bitonic_sort_avx512.cpp -o bitonic_sort_avx512.x

kb24850@morpheus:~/cs6850-sum25$ ./bitonic_sort_avx512.x

Blockwise Merge Sort (scalar merge) SUCCESS

Blockwise Merge Sort Time: 9 ms

std::stable_sort Time: 4 ms

kb24850@morpheus:~/cs6850-sum25$ 

# Step 5 Output:

kb24850@morpheus:~/cs6850-sum25$ g++ -std=c++17 -mavx512f -O3 bitonic_sort_avx512.cpp -o bitonic_sort_avx512.x

kb24850@morpheus:~/cs6850-sum25$ ./bitonic_sort_avx512.x

Blockwise Merge Sort SUCCESS

Blockwise Merge Sort Time: 9 ms

std::stable_sort Time: 4 ms

kb24850@morpheus:~/cs6850-sum25$ 

# Step 4 Output:

kb24850@morpheus:~/cs6850-sum25$ g++ -std=c++17 -mavx512f -O3 bitonic_sort_avx512.cpp -o bitonic_sort_avx512.x

kb24850@morpheus:~/cs6850-sum25$ ./bitonic_sort_avx512.x

Blockwise Merge Sort SUCCESS

Blockwise Merge Sort Time: 8 ms

std::stable_sort Time: 5 ms

kb24850@morpheus:~/cs6850-sum25$ 

# Step 3 Output:

kb24850@morpheus:~/cs6850-sum25$ g++ -std=c++17 -mavx512f -O3 bitonic_sort_avx512.cpp -o bitonic_sort_avx512.x

kb24850@morpheus:~/cs6850-sum25$ ./bitonic_sort_avx512.x

SIMD 32-merge SUCCESS!

kb24850@morpheus:~/cs6850-sum25$ 

# Step 2 Output:

kb24850@morpheus:~/cs6850-sum25$ g++ -std=c++17 -mavx512f -O3 bitonic_sort_avx512.cpp -o bitonic_sort_avx512.x

kb24850@morpheus:~/cs6850-sum25$ ./bitonic_sort_avx512.x

SIMD Block Sort+Copy SUCCESS

SIMD Block Sort+Copy Time: 2 ms

std::stable_sort Time: 6 ms

kb24850@morpheus:~/cs6850-sum25$ 

# Step 1 Output:

kb24850@morpheus:~$ cd cs6850-sum25

kb24850@morpheus:~/cs6850-sum25$ g++ -std=c++17 -mavx512f -O3 bitonic_sort_avx512.cpp -o bitonic_sort_avx512.x

kb24850@morpheus:~/cs6850-sum25$ ./bitonic_sort_avx512.x

Bitonic Scalar Sort SUCCESS

Bitonic Scalar Sort Time: 18 ms

std::stable_sort Time: 3 ms

kb24850@morpheus:~/cs6850-sum25$ 

--------------------------------------------------------------------------------------------------------------------------
== We're Using GitHub Under Protest ==

This project is currently hosted on GitHub.  This is not ideal; GitHub is a
proprietary, trade-secret system that is not Free and Open Souce Software
(FOSS).  We are deeply concerned about using a proprietary system like GitHub
to develop our FOSS project. I have a [website](https://bellKevin.me) where the
project contributors are actively discussing how we can move away from GitHub
in the long term.  We urge you to read about the [Give up GitHub](https://GiveUpGitHub.org) campaign 
from [the Software Freedom Conservancy](https://sfconservancy.org) to understand some of the reasons why GitHub is not 
a good place to host FOSS projects.

If you are a contributor who personally has already quit using GitHub, please
email me at **bellKevin@pm.me** for how to send us contributions without
using GitHub directly.

Any use of this project's code by GitHub Copilot, past or present, is done
without our permission.  We do not consent to GitHub's use of this project's
code in Copilot.

![Logo of the GiveUpGitHub campaign](https://sfconservancy.org/img/GiveUpGitHub.png)

<p align="right">(<a href="#readme-top">back to top</a>)</p>
