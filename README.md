<a name="readme-top"></a>

# Step 8 Output:

kb24850@morpheus:~/cs6850-sum25$ g++ -std=c++20 -mavx512f -O3 -fopenmp bitonic_sort_avx512.cpp -o bitonic_sort_avx512.x

kb24850@morpheus:~/cs6850-sum25$ ./bitonic_sort_avx512.x

Allocating arrays with 16777216 integers

Using up to 64 threads

Running unit tests...

  Test descending 32 elements
  
Initial block sort (size 32)

  Test ascending 32 elements
  
Initial block sort (size 32)

  Test random 64 elements
  
Initial block sort (size 32)

Merging blocks of 32 into 64...

Unit tests passed

Sorting 16777216 random integers...

Initial block sort (size 32)

Merging blocks of 32 into 64...

Merging blocks of 64 into 128...

Merging blocks of 128 into 256...

Merging blocks of 256 into 512...

Merging blocks of 512 into 1024...

Merging blocks of 1024 into 2048...

Merging blocks of 2048 into 4096...

Merging blocks of 4096 into 8192...

Merging blocks of 8192 into 16384...

Merging blocks of 16384 into 32768...

Merging blocks of 32768 into 65536...

Merging blocks of 65536 into 131072...

Merging blocks of 131072 into 262144...

Merging blocks of 262144 into 524288...

Merging blocks of 524288 into 1048576...

Merging blocks of 1048576 into 2097152...

Merging blocks of 2097152 into 4194304...

Merging blocks of 4194304 into 8388608...

Merging blocks of 8388608 into 16777216...

Bitonic vector sort time: 515.688 ms

Verification: sorted

std::stable_sort time: 1551.26 ms

Results match: yes

kb24850@morpheus:~/cs6850-sum25$ 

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







Morpheus Connection Information

Morpheus is our Linux server for which we will use frequently. To connect

1) Ensure you are on Weber State's network. Most of you will likely be off campus, and so use the Weber State VPN tool: https://www.weber.edu/help/kb/vpn_install.html

Links to an external site.

2) Use SSH to connect to Morpheus. I use PuTTY on Windows. If your OS has an ssh tool built in, you can use that. VS Code has an extension we will use soon too.

3) Connect to morpheus.users.weber.edu.

Your username is the first name letter + last name letter + last 5 of W#.  For example, if your name is John Smith and your W is W01234567, then your username is js34567.
Your password is your first name + cs!. In the prior example, your password is Johncs!





VS Code Remote Explorer

To code remotely, I would recommend the following:

In VS Code, install the Extension: Remote Explorer, by Microsoft.

Also install Remote - SSH, by Microsoft.

In the left sidebar, find the Remote Explorer icon. Then click on the + next to SSH:

In the Command Palette, enter your connection information (username@server)

Let it update a config file (I selected the one in my home directory)

The config window should open with that information. Also to the left you should now see an entry for that server. Mouse over and select the arrow.

This will open a new Window. On first configuration, select the platform of Linux. The first time will also supply an SSH fingerprint. That's fine. Then enter your password.

If it all worked, then click on the new file icon and Open Folder:

In the Command Palette, it should select your home folder on the Linux server. You will need to enter your password again.

You should now see your directory. Let's test it. Create a new folder and label it cs6850-sum25:

Then in the left sidebar, find and open that directory. Click on the New File icon. Create a file called: "hello.cc". In it put code like the following:

Make sure to save it! If you have a circle in the tab, it's not saved. I've learned it's best to just select File->Auto Save

Click on Terminal->New Terminal. In the Terminal frame, change to the directory: cd cs6850-sum25 and hit enter.

Try to compile: g++ hello.cc -o hello.x

Run it: ./hello.x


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
