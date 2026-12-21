# ট্রেন চলে গেলে
## After the Train · Kulaura Junction

A short animated winter night at কুলাউড়া জংশন. The train is already moving. A hand lifts in a window, the last coach passes, and the camera returns to the bench. The picture ends two seconds before the sound.

This is an artistic reconstruction based on the six station photographs supplied for the film. The brick towers, projecting lookout, platform roof, prayer-room mural, sign lettering, benches and train are modelled in code. The two sides of the station combine details from different views and dates. Distances, lighting, clock time, train movement and the two characters are fictional. No reference photograph is used as a background.

## Playing the film

Each file runs 42 seconds at 24 fps. Both compositions have their own camera blocking. Each has an original score and a second version with only the station soundscape. H.264 High in a fast-start MP4 carries the picture with 48 kHz AAC stereo.

| Frame | Original score | Station sounds only |
|---|---|---|
| 1920 × 1080 | Kulaura_Landscape.mp4 | Kulaura_Landscape_ASMR.mp4 |
| 1080 × 1920 | Kulaura_Portrait.mp4 | Kulaura_Portrait_ASMR.mp4 |

## Rebuilding

The archive contains the source. The movie files and system libraries are separate. Use a new writable directory on x86-64 Linux. The build was designed for a CPU with eight available threads. Provide several GB of RAM, several GB of working space and the following dependencies.

- Bash, GCC with C++17 and OpenMP, Intel Embree 4 with the libembree4.so.4 ABI, TBB, EGL and OpenGL ES 3 with RGBA16F texture filtering. Mesa llvmpipe with a surfaceless EGL context works without a GPU.
- Python 3 with NumPy, SciPy and Pillow with complex script shaping. The typesetting program uses Noto Sans Bengali and DejaVu fonts in /usr/share/fonts/truetype. See the five font paths in type.py.
- FFmpeg and ffprobe with libx264 and AAC. The final files were produced using FFmpeg 7.1.6.

Use the shell commands below from the extracted folder.

```sh
bash build_film.sh test
bash build_film.sh all
```

The test makes small stills from each shot before the final printing and fade. The full build synthesizes audio, renders 2,016 frames and checks the four MP4s in the delivery directory. Individual stages can also be run with build, sound, picture and export. If the rendered shots already exist, run the sound stage and then export to replace the mixes. A roll is complete when its temporary name changes to roll-l0.mp4 or the corresponding shot name. Set OUT to write finished MP4s to another directory. No external web or generation service is used. Render time, light sampling, font metrics and bitstreams can vary across hardware and installed versions.

## Inside the film

| Seconds | Camera and sound |
|---|---|
| 0–7 | Empty bench, focus on the nameboard, the train moving to the right of frame. Glass, bell and the first horn. |
| 7–13 | Mother and son in one shot, a hand to the heart. The piano enters. |
| 13–19 | Looking back from the moving window. Her smile fades, the platform lengthens. |
| 19–25.25 | Last coach. Red lamps diffuse into fog. |
| 25.25–28.5 | She gathers the edge of her shawl. Cloth and breath become audible. |
| 28.5–34 | Across two tracks to the Kulaura brickwork. Last phrase of the bamboo flute. |
| 34–42 | Original angle without the train. The tea stall closes. Wind carries a leaf, then two seconds of darkness. |

The rendering entry point is film.cpp. Station geometry is in station.h, junction.h, tea.h and life.h. The camera tracks in land.cam and port.cam share the motion path in views.h. The people, clothing, hands and expressions use procedural surfaces, joint constraints and keyframed gestures. twilight.h integrates moving fog in depth. temporal.h uses ray-traced keyframes with world-space reprojection, fresh visibility tests and new facial samples. gate.cpp runs exposure.glsl on the linear render, followed by a small finishing pass in print.cpp.

The bell, train, horn, air, glass and clothing are synthesized by signals.py, diesel.py and winter.py. The chamber arrangement in score.py and melody.py uses a simulated felt piano, bowed strings and a breath-driven bamboo flute. mix.py renders the two stereo masters with identical action timing. The scene uses no recorded voices, songs, field recordings or footage.

The bundled rendering helpers in lightstudy.h and exposure.glsl include MIT-licensed code by gokayfem. The license is included as SHADER_LICENSE.

## The son at the window

The shot from 7 to 13 seconds uses 144 fully traced frames for each composition. The cameras follow the window at different distances to keep both people in frame. The final 29 seconds and the sound design carry over from the previous cut.

The head profiles and expression tracks are in portrait.h. The hair in groom.h and the beard in whiskers.h follow the head as it turns. Skin and hair receive the warm light from the carriage and cooler platform light in skinlight.h. The arm rig in passenger.h lets the free hand leave the window, touch his chest and return to rest. The elbow swivels around the line from shoulder to wrist to clear the sill.

To check the nod and wave in isolation after building, use these commands.

```sh
bash stills l 1920 7.125 8.5 8.92 10.25 12.75
bash stills p 1920 7.125 8.5 8.92 10.25 12.75
```

The separate comparison uses a closer tracking lens for both models. It is an inspection render and the film retains the wide two-person shot.
