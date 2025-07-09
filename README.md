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

You can also build the C++ benchmark driver that automatically runs several
thread counts. This driver expects the `list` executable to already exist, so
compile `concurrentLinkedList.cpp` first:

```bash
g++ -std=c++17 -O2 run_lists.cpp -o run_lists
```

## Running

Run the list program directly by specifying the implementation (either
`mutex` or `lockfree`) and the number of threads to use:

```bash
./list mutex 4
./list lockfree 4
```

To execute the benchmark across multiple thread counts, use the Python helper
script or the compiled C++ driver (which invokes the `list` binary):

```bash
python3 run_lists.py --max_threads 64
# or
./run_lists --max_threads 64
```

<p align="right"><a href="#readme-top">back to top</a></p>
