Compressonator lite
===================

Do you only want the BC1-7 texture compression library portion of
[Compressonator](https://github.com/GPUOpen-Tools/compressonator), without the
repo weighing hundreds of megabytes? Do you want it to actually build on Linux?
This fork is for you and me.

This fork removes most of Compressonator, only leaving in things related to
texture compression. The CMake files have also been revised to hopefully make it
much easier to build than the regular Compressonator.

It also assumes that you can compile C++17.

The original README.md is available [here](compressonator-readme.md).
