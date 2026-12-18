# Resources

- `command.gp`: gnuplot commands run by `process_06b.c`.
- `test_pattern.mp4`: 8 s test pattern with a beeping 440 Hz tone, played
  by `process_09.c` with VLC. It was generated for this repository, and is
  dedicated to the public domain (CC0 1.0), with:

  ```
  ffmpeg -f lavfi -i "testsrc2=size=480x270:rate=25:duration=8" \
         -f lavfi -i "sine=frequency=440:beep_factor=4:duration=8" \
         -c:v libx264 -preset veryslow -crf 30 -pix_fmt yuv420p \
         -c:a aac -b:a 64k -shortest -movflags +faststart test_pattern.mp4
  ```
