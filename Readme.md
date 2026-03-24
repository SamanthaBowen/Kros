# Kros

**<https://kros.dev>**

This repository is for the development of the Kros operating system.

Kros aims to be an operating system and operating system interface primarily for portable wearable computers with a virtual reality and augmented reality user interface.

Kros is currently incomplete and may or may not run at any given time.

## Subprojects

Please note that these descriptions are for what they should be and not what they are. Functionality and usage is not guaranteed.

* Kros Services: services with a Server application and Client libraries
	* `Kros.Core`: the microkernel-style Core service
	* `Kros.Aux`: Auxiliary services, a set of common non-microkernel services and macrokernel interfaces
		* `Clipboards`: provides copy and paste functionality
		* `Editing`: provides undo and redo functionality
		* `Fonts`: provides access to fonts
		* `Geolocation`: provides geolocation tracking
		* `Graphics`: Graphics services
			* `Colors`: provides display color profile functionality
			* `OpenGl`: OpenGL API implementation
		* `Input`: provides input devices and methods
		* `Media`: handles multimedia streams
		* `X11`: emulated X11 for compatability with traditional desktop software
	* `Kros.XrUi`: XR UI service, the XR (eXtended Reality) user interface service
* `Kros.Sdk`: SDK (Software Development Kit), software development tools for Kros
	* `Simulator`: Simulator of Kros environment
* Internal Tools: for use by developers of this project
	* `RemoteSkeletonServer`: Remote Skeleton tracking Server, for use as hand tracking input.
	* `Viejo`: A currently unused C++ wrapper for the Mono runtime embedding library.

## Current Status

| Subproject                           | Status                                                                    |
| ------------------------------------ | ------------------------------------------------------------------------- |
| `Kros.Sdk.Simulator`                 | Works as proof-of-concept, but requires assets not in the repository.     |
| `Kros.XrUi.Server`                   | Incomplete, but used as a library by Simulator                            |
| `Kros.Aux.Clipboards.Server`         | Incomplete, but used as a library by Simulator                            |
| `Kros.Aux.Editing.Server`            | Incomplete                                                                |
| `Kros.Aux.Fonts.Client`              | Incomplete, but used by Simulator                                         |
| `Kros.Aux.Geolocation.Server`        | Incomplete, but used as a library by Simulator                            |
| `Kros.Aux.Graphics.Colors.Client`    | Incomplete, but used as a library by Simulator                            |
| `Kros.Aux.Graphics.OpenGl.Client`    | Practically useless, but worked as proof-of-concept for projection hacks. |
| `Kros.Input.Client`                  | Incomplete, but used by Simulator.                                        |
| `Kros.Media.Client`                  | Incomplete, but used by Simulator.                                        |
| `Kros.X11.Server`                    | Practically useless.                                                      |
| `Kros.Core`                          | Practically useless.                                                      |
| `Kros.Utils`                         | Useful throughout the whole project.                                      |
| Internal Tool `RemoteSkeletonServer` | Works                                                                     |
| Internal Tool `Viejo`                | Seems to work, but not currently used.                                    |

## Trying Out the Simulator

These instructions assume that:

* you have sufficient knowledge of Linux and software development so you can fill in any gaps in these instructions.
* you either have access to the asset and configuration files not included in this repository, or can make changes so they're no longer required.

If you're having trouble, feel free to reach out to me.

### On Ubuntu (including on NVIDIA Jetson)

If you don't have `git` already, you will need to install that with `sudo apt install git`.

First, go ahead and install everything you will need to build and run the Simulator. This includes:

* for building
	* `cmake`
	* `ninja-build`
	* `clang` (possibly avoidable by editing toolchain file, but `gcc` is untested)
	* if building with MediaPipe
		* `bazel`
	* if building with MediaPipe and Skia
		* `generate-ninja`
* for compiling and running
	* `libatlas-base-dev`
	* `libfreetype-dev`
	* `libgl-dev`
	* `libglfw3-dev`
	* `libglm-dev`
	* `libharfbuzz-dev`
	* `liblcms2-dev`
	* `libopenxr-dev`
	* `libsdl3-dev`
	* `libssl-dev`
	* `libv4l-dev`
	* `libvlc-dev`
	* `libxaw7-dev`
	* `libxrandr-dev`
	* `qtbase5-dev`
	* if building with MediaPipe and Skia
		* `libfontconfig-dev`
		* `libjpeg-dev`

You can install all that with `sudo apt install [packages]` with "`[packages]`" replaced with the package names. However, there may be a few more packages you need like the package for OpenCL header files.

Next, setup up the Kros directory and clone the repository into a subdirectory. Due to the heavy use of Git submodules, you should clone it recursively.

```
mkdir Kros
cd Kros
git clone --recursive https://github.com/SamanthaBowen/Kros.git repo
```

You can technically put your build directory anywhere, but for a Release with Debug information build using Ninja, you should set it up the following way.

```
cd repo # (or wherever the cloned repository is)
cd build
mkdir Ninja-RelWithDebInfo
cd Ninja-RelWithDebInfo
cmake -DCMAKE_BUILD_TYPE=RelWithDebInfo -GNinja ../..
```

In that directory, once you're ready, compile with `ninja`.

Don't forget to copy the missing asset and configuration files to the appropriate locations.

Finally, when you're ready to run the Simulator, your current directory needs to be `Kros`. From there, do `repo/build/Ninja-RelWithDebInfo/Kros.Sdk/Simulator/Kros.Sdk.Simulator` to run the executable. You can run it with `--help` to get some information about the options it accepts, but it will help a lot to read the source code.

## Repository Structure

* `build/utils`: Build utilities and output
	* `utils`: Utilities, including tools and scripts.
* `doc`: Documentation
	* `doxygen`: additional Doxygen documentation comment files
* `external`: External projects, including build information and some Git submodules.
* `external-licenses`: Licenses for External software used by this project.
* `internal-tools`: Internal Tools
	* `RemoteSkeletonServer`: Remote Skeleton tracking Server subproject
	* `Viejo`: Viejo subproject
* `Kros.Aux`: Auxiliary Services subprojects
	* `Clipboards.Server`: Clipboards Server library
	* `Editing.Server`: Editing Server library
	* `Fonts.Client`: Fonts Client library
	* `Geolocation.Server`: Geolocation Server library
	* `Geolocation.Test`: Geolocation Server library Test program
	* `Graphics`: Auxiliary Graphics subprojects
		* `Colors.Client`: Colors Client library
		* `OpenGl.Client`: OpenGL Client library
		* `OpenGl.Test`: OpenGL Client library Test
	* `Input.Client`: Input Client library
	* `Media.Client`: Media Client library
	* `Media.Test`: Media Client library Test program
	* `X11.Server`: X11 emulation Server library
* `Kros.Core.Client`: Core Client library
* `Kros.Core.Common`: Core Common code, shared code between Core libraries and server.
* `Kros.Core.Server`: Core Server application
* `Kros.Core.Standalone`: Core Standalone library, a standalone subset of Core, but it's currently unused.
* `Kros.Sdk`: SDK
	* `Simulator`: SDK Simulator
* `Kros.Utils`: C++ Utility library
* `Kros.Utils.Test`: C++ Utility library Test program.
* `Kros.XrUi.Server`: XR UI Server library

## License

Kros is licensed under the **GNU General Public License v3.0** (see [`License.txt`](License.txt)).

External software and assets, such as dependancies in the `external` folder, are licensed under their respective licenses. You can find more information [here](external-licenses/index).
