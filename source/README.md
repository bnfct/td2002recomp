# The toolkit's changed source

`xboxrecomp-changes.patch` holds every change made to
[xboxrecomp](https://github.com/apexJCL/xboxrecomp), the toolkit this port is built with, including
its LGPL 2.1 parts from [xemu](https://github.com/xemu-project/xemu). It applies to commit
`f3ed095e43101f2f453abc004551174ecd2b7bd7`:

    git clone https://github.com/apexJCL/xboxrecomp.git
    cd xboxrecomp
    git checkout f3ed095e43101f2f453abc004551174ecd2b7bd7
    git apply ../xboxrecomp-changes.patch
