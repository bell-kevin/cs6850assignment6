<a name="readme-top"></a>

# 

## Building

This project uses a single C++ program that implements both the mutex and
lock‑free versions of the linked list.  Compile it with `g++`:

```bash
g++ -std=c++17 -O2 concurrentLinkedList.cpp -o list
```



## Running

To execute the benchmark across multiple thread counts without compiling
another program, pass the `--max_threads` option:


```bash
./list --max_threads 64
```

## Output

kb24850@morpheus:~/cs6850-sum25$ g++ -std=c++17 -O2 concurrentLinkedList.cpp -o list

kb24850@morpheus:~/cs6850-sum25$ ./list --max_threads 64

Running mutex with 1 threads

....................................................................................................

Elapsed (mutex): 0.0163206s

Running mutex with 2 threads

....................................................................................................

Elapsed (mutex): 0.0765893s

Running mutex with 4 threads

....................................................................................................

Elapsed (mutex): 0.196319s

Running mutex with 8 threads

....................................................................................................

Elapsed (mutex): 0.216378s

Running mutex with 16 threads

....................................................................................................

Elapsed (mutex): 0.247312s

Running mutex with 32 threads

....................................................................................................

Elapsed (mutex): 0.215996s

Running mutex with 64 threads

....................................................................................................

Elapsed (mutex): 0.245324s

Running lockfree with 1 threads

....................................................................................................

Elapsed (lock-free): 0.0241194s

Running lockfree with 2 threads

....................................................................................................

Elapsed (lock-free): 0.0200434s

Running lockfree with 4 threads

....................................................................................................

Elapsed (lock-free): 0.0266156s

Running lockfree with 8 threads

....................................................................................................

Elapsed (lock-free): 0.0221369s

Running lockfree with 16 threads

....................................................................................................

Elapsed (lock-free): 0.018336s

Running lockfree with 32 threads

....................................................................................................

Elapsed (lock-free): 0.0169568s

Running lockfree with 64 threads

....................................................................................................

Elapsed (lock-free): 0.0119104s

Summary (threads : seconds):

Mutex:

1: 0.0163206

2: 0.0765893

4: 0.196319

8: 0.216378

16: 0.247312

32: 0.215996

64: 0.245324

Lock-free:

1: 0.0241194

2: 0.0200434

4: 0.0266156

8: 0.0221369

16: 0.018336

32: 0.0169568

64: 0.0119104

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




<p align="right"><a href="#readme-top">back to top</a></p>
