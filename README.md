<a name="readme-top"></a>

# 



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


## Building

This project uses a single C++ program that implements both the mutex and
lock‑free versions of the linked list.  Compile it with `g++`:

```bash
g++ -std=c++17 -O2 concurrentLinkedList.cpp -o list
```



The benchmark driver from `run_lists.cpp` is now compiled into the `list`
program itself. Run it with the `--driver` option and an optional
`--max_threads` argument to automatically test a range of thread counts.


## Running

Run the program directly by specifying the implementation (`mutex` or
`lockfree`) and the number of threads to use:

```bash
./list mutex 4
./list lockfree 4
```

To run the integrated benchmark driver instead, simply pass `--driver` and any
optional arguments:

```bash
./list --driver --max_threads 64
```


To execute the benchmark across multiple thread counts without compiling
another program, pass the `--max_threads` option:


```bash
./list --max_threads 64
```

<p align="right"><a href="#readme-top">back to top</a></p>
