*This project has been created as part of the 42 curriculum by kexu, qixu.*

# miniRT

## Description

miniRT is our first ray tracer, written in C with the MiniLibX library.

You describe a 3D scene in a small text file (`.rt`): where the camera is,
where the lights are, and which objects are in the scene. The program reads
this file and draws the image in a window. For each pixel, it sends a ray
from the camera, finds the first object the ray hits, and decides how bright
that point is, depending on the lights and on the shadows of other objects.

The mandatory version can draw spheres, planes and cylinders, with ambient
light, one spot light and hard shadows. For example, `scenes/valid/03_demo.rt`
shows a red sphere and a blue cylinder standing on a grey floor.

The bonus version adds shiny highlights, checkerboard patterns, several
colored lights, cones and textures (bump maps and images).
Our demo scene is a small Halloween night: carved pumpkins with ridged skin
and glowing faces, a ghost, a witch hat, candles, candy corn and a moon in
the sky.
You can see it with `./miniRT_bonus scenes/bonus/05_halloween.rt`.

If the scene file has any mistake (unknown element, missing value, value out
of range...), the program prints `Error` with a short explanation and exits.

## Instructions

### Build

```bash
make          # builds ./miniRT (mandatory part)
make bonus    # builds ./miniRT_bonus (bonus part)
make clean    # removes object files
make fclean   # removes object files and programs
make re       # rebuilds everything
```

### Run

```bash
./miniRT scenes/valid/03_demo.rt
./miniRT_bonus scenes/bonus/03_texture_bump_glow.rt
```

Run the programs from the root of the repository, because texture paths in
the `.rt` files are relative to it. Press `ESC` or click the window's close
button to quit.

### Scene file format

- One element per line. Empty lines are ignored.
- Fields are separated by spaces or tabs.
- Elements can appear in any order.
- `A`, `C` and `L` must each appear exactly once (in the bonus, `L` can appear
  several times).
- Colors are integers in `[0,255]`. Ratios are in `[0,1]`.
- Direction vectors have each component in `[-1,1]`, cannot be `0,0,0`,
  and are normalized by the program.
- The FOV must be strictly between 0 and 180.

| Id   | Fields | Example |
|------|--------|---------|
| `A`  | ratio, color | `A 0.2 255,255,255` |
| `C`  | position, direction, FOV | `C -50,0,20 0,0,1 70` |
| `L`  | position, brightness, color | `L -40,0,30 0.7 255,255,255` |
| `sp` | center, diameter, color | `sp 0,0,20 20 255,0,0` |
| `pl` | point, normal, color | `pl 0,0,-10 0,1,0 0,0,225` |
| `cy` | center, axis, diameter, height, color | `cy 50,0,20.6 0,0,1 14.2 21.42 10,0,255` |
| `co` *(bonus)* | apex, axis (apex → base), base diameter, height, color | `co 0,10,5 0,-1,0 8 10 255,165,0` |

### Bonus: optional object parameters

These can be added at the end of any object line (`sp`, `pl`, `cy`, `co`),
in any order. Each one can be used only once per object, and must not
contain spaces.

| Parameter | Meaning | Example |
|-----------|---------|---------|
| `spec:ks,shine` | specular highlight. `ks` in `[0,1]`, `shine > 0` | `spec:0.5,32` |
| `checker:R,G,B,scale` | checkerboard: second color and square size (`> 0`) | `checker:255,255,255,4` |
| `bump:path` | bump map (`.xpm`, used as a height map) | `bump:textures/pumpkin.xpm` |
| `tex:path` | color texture (`.xpm`) | `tex:textures/moon.xpm` |
| `glow` | the texture ignores lights and shadows (needs `tex:`) | `glow` |

Example:

```
sp -8,0,5 8 255,140,0 bump:textures/pumpkin.xpm spec:0.3,20
pl 0,-5,0 0,1,0 255,255,255 checker:40,40,40,4
```

## Team

- **kexu**: math, camera, intersections, lighting, rendering
- **qixu**: scene parser, MiniLibX window and events, memory cleanup and
  error handling

## Resources

- [MiniLibX documentation (harm-smits)](https://harm-smits.github.io/42docs/libs/minilibx/introduction.html)
- [Ray Tracing in One Weekend](https://raytracing.github.io/books/RayTracingInOneWeekend.html)
- [Scratchapixel: ray-sphere and ray-plane intersection](https://www.scratchapixel.com/)
- [Phong reflection model (Wikipedia)](https://en.wikipedia.org/wiki/Phong_reflection_model)
- [Bump mapping (Wikipedia)](https://en.wikipedia.org/wiki/Bump_mapping)

### Use of AI

We used AI tools for the following purposes:

- explaining concepts (pointers and structs, normalized vectors, the Phong
  model, how MiniLibX loads images)
- reviewing our code and pointing out bugs, memory leaks and Norm errors
- generating test scene files for valid and invalid input
- helping us write a first draft of this README

All the project code was written by us.
