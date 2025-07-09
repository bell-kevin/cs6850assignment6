<a name="readme-top"></a>

# 

kb24850@morpheus:~/cs6850-sum25$ g++ -std=c++17 -O2 concurrentLinkedListMutex.cpp -o list_mutex

kb24850@morpheus:~/cs6850-sum25$ g++ -std=c++17 -O2 concurrentLinkedListLockFree.cpp -o list_lockfree

kb24850@morpheus:~/cs6850-sum25$ python3 run_lists.py --max_threads 64

Running list_mutex with 1 threads

....................................................................................................

Elapsed (mutex): 0.0157998s

Running list_mutex with 2 threads

....................................................................................................

Elapsed (mutex): 0.0628914s

Running list_mutex with 4 threads

....................................................................................................

Elapsed (mutex): 0.160688s

Running list_mutex with 8 threads

....................................................................................................

Elapsed (mutex): 0.194677s

Running list_mutex with 16 threads

....................................................................................................

Elapsed (mutex): 0.22507s

Running list_mutex with 32 threads

....................................................................................................

Elapsed (mutex): 0.201631s

Running list_mutex with 64 threads

....................................................................................................

Elapsed (mutex): 0.244479s

Running list_lockfree with 1 threads

....................................................................................................

Elapsed (lock-free): 0.0230649s

Running list_lockfree with 2 threads

....................................................................................................

Elapsed (lock-free): 0.019004s

Running list_lockfree with 4 threads

....................................................................................................

Elapsed (lock-free): 0.0270287s

Running list_lockfree with 8 threads

....................................................................................................

Elapsed (lock-free): 0.0222195s

Running list_lockfree with 16 threads

....................................................................................................

Elapsed (lock-free): 0.0189389s

Running list_lockfree with 32 threads

....................................................................................................

Elapsed (lock-free): 0.0174324s

Running list_lockfree with 64 threads

....................................................................................................

Elapsed (lock-free): 0.0150254s

Summary (threads : seconds):

Mutex:

1: 0.015800

2: 0.062891

4: 0.160688

8: 0.194677

16: 0.225070

32: 0.201631

64: 0.244479

Lock-free:

1: 0.023065

2: 0.019004

4: 0.027029

8: 0.022219

16: 0.018939

32: 0.017432

64: 0.015025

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
