# ASCII Skull

A spinning, shaded 3D skull in your terminal. One C++ file, no dependencies, no mesh or model files: the skull is built from math and rendered one character at a time.

<p align="center">
  <img src="docs/skull.gif" alt="An ASCII skull rotating, shaded with punctuation characters" width="500">
</p>

## Quick start

```sh
git clone https://github.com/xandermckie/ascii-skull.git
cd ascii-skull
g++ -O2 -std=c++17 -o skull skull.cpp
./skull
```

You need a C++17 compiler and a terminal that understands ANSI escape codes, at least 70 columns by 35 rows.

| Command | What it does |
| --- | --- |
| `./skull` | Animate until you press `Ctrl-C` |
| `./skull --once` | Print the front view once and exit |

The animation hides the cursor, and `Ctrl-C` does not bring it back. Run `tput cnorm` (or `reset`) to restore it.

## One frame

Output of `./skull --once`:

```text
             $$$##
         @@@@@@$$$$##*
       @@@@@@@@@@$$$##**
     @@@@@@@@@@@@$$$###**!
    @@@@@@@@@@@@@@$$$##**!!
   @@@@@@@@@@@@@@@$$$##**!!=
  @@@@@@@@@@@@@@@$$$$##**!!==
 $@@@@@@@@@@@@@@@$$$###**!!==;
 $@@@@@@@@@@@@@@$$$$###**!!==;
$$@@@@@@@@@@@@@$$$$###***!!==;:
$$@@@@@@@@@@@@$$$$###***!!==;;:
$$$@@@@#~~@@@@$$$$##*-~!!!==;;:
#$$@@@:;==!!@@@$$$$~:;=!!!==;::
#$$@@:=!**##*@@$$$:;=!*###=;;:~
##$@@=!*#$$$$@@@$$;!*#$$$$!;;:~
*#$@@!*#$@@@@@@@$$=*#$@@@@@;:~-
 *$@@!*$@@@@@@@$$$$*#$@@@@=;:~
 !#$@@*$@@@@@@@:$$$##$@@@*=;~-
  #$@@@@@@@$$$:*#######**!=;~
   #$@@$$$$$$#=$@###****!!;:
   *#$$$######!@@******!!=;~
    *#####*****#*!!!!!!!=;~
    !####******!!!!!!!!!=:-
     #@@@$*****!!!!!!#$#!~
      $$#$#$*$*$*$*#*##*=
      $$#$#$#$#$#$#$#*#*=
      $$$@$@#@#$#$#$#$$#=
      =!===============;-
```

## How it works

**1. The shape is a signed distance function.** `sdf()` returns the approximate distance from any point to the skull's surface. It combines a few primitives:

| Part | Primitive | Operation |
| --- | --- | --- |
| Cranium | ellipsoid | base shape |
| Jaw and cheekbones | rounded box, ellipsoid | smooth union |
| Eye sockets and nose | ellipsoids | carved out |
| Teeth gaps and jaw line | thin boxes | carved out |

**2. Each character is one ray.** For every cell of a 70 × 34 grid, a ray is sphere-traced: it steps forward by the distance `sdf()` reports until it hits the surface or leaves the scene. The projection is orthographic, so all rays are parallel.

**3. Lighting picks the character.** The surface normal comes from the gradient of `sdf()`. Its dot product with a light from the upper left front selects a character from this ramp, dark to bright:

```text
.,-~:;=!*#$@
```

**4. Spinning.** Each frame rotates the rays and the light around the vertical axis by 0.07 radians, so the light stays fixed relative to you while the skull turns. There is a 40 ms pause between frames, and a full turn takes about 90 frames.

## Make it your own

All of these are in [`skull.cpp`](skull.cpp):

| To change | Edit |
| --- | --- |
| Output size | `W` and `H` |
| Shading characters | `ramp` (also update `11.99f` and `11` if the length changes) |
| Spin speed | the `a += 0.07f` step, or the 40 ms sleep |
| Light direction | the vector `L` |
| The skull itself | `sdf()` |
