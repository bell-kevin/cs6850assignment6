<a name="readme-top"></a>

# 

kb24850@morpheus:~/cs6850-sum25$ g++ -std=c++17 -O2 concurrentLinkedList.cpp -o list

kb24850@morpheus:~/cs6850-sum25$ python3 run_lists.py --max_threads 64

Running list mutex with 1 threads

....................................................................................................

Elapsed (mutex): 0.00624486s

Running list mutex with 2 threads

....................................................................................................

Elapsed (mutex): 0.0673907s

Running list mutex with 4 threads

....................................................................................................

Elapsed (mutex): 0.115246s

Running list mutex with 8 threads

....................................................................................................

Elapsed (mutex): 0.215946s

Running list mutex with 16 threads

....................................................................................................

Elapsed (mutex): 0.231597s

Running list mutex with 32 threads

....................................................................................................

Elapsed (mutex): 0.223557s

Running list mutex with 64 threads

....................................................................................................

Elapsed (mutex): 0.25429s

Running list lockfree with 1 threads

....................................................................................................

Elapsed (lock-free): 0.0235374s

Running list lockfree with 2 threads

....................................................................................................

Elapsed (lock-free): 0.0217991s

Running list lockfree with 4 threads

....................................................................................................

Elapsed (lock-free): 0.0270689s

Running list lockfree with 8 threads

....................................................................................................

Elapsed (lock-free): 0.0222444s

Running list lockfree with 16 threads

....................................................................................................

Elapsed (lock-free): 0.0191691s

Running list lockfree with 32 threads

....................................................................................................

Elapsed (lock-free): 0.019026s

Running list lockfree with 64 threads

....................................................................................................

Elapsed (lock-free): 0.015502s

Summary (threads : seconds):

Mutex:

1: 0.006245

2: 0.067391

4: 0.115246

8: 0.215946

16: 0.231597

32: 0.223557

64: 0.254290

Lock-free:

1: 0.023537

2: 0.021799

4: 0.027069

8: 0.022244

16: 0.019169

32: 0.019026

64: 0.015502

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
