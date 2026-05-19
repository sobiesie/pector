# pector: Percussive sound detector

pector allows to detect percussive onsets in an audio stream. pector works on traditional computers, in the browser and on embedded devices like the ESP32. It does this by using portable ANSI C as its main programming language.

The main goal of pector is to react to double claps. With some glue code and pector, you can clap twice to put on a light, push code to github, control ventilation, start a dishwasher, ... 

![Clap for light](media/clap_for_light.gif)

Fig: an example of the intended use: clap for light

# pector: how?

pector expects a mono stream of audio samples in the form of 32 bit floating point. These are grouped into blocks and for each block the loudness is calculated and how 'percussive' the sound is. If the loudness is over a threshold **and** the 'precussiveness' is over another theshold then a percussive sound is detected.

There is some additional processing to prevent false positives. A 'double clap' is simply two percussive sounds within a small time window.

The input audio for pector can come from an audio file but it is more likely to come from a microphone to react to environmental sounds.

## pector on traditional computers

On traditional computers a c compiler and the make build tool are both needed. To make pector more easy to use [ffmpeg](http://ffmpeg.org) and Ruby should also be available. To install and use pector:

```
git clone 
cd pector
make
ffmpeg -hide_banner -loglevel panic  -f avfoundation -i 'none:default' -ac 1 -ar 16000 -f f32le -acodec pcm_f32le pipe:1 | bin/pector_c
```

The last command listens to incoming audio from the default microphone and pipes it to the pector binary which is called `bin/pector_c`. This `ffmpeg` command expects a macOS system and probably looks slightly different for your system. See here to e.g [capture audio with pulseaudio](https://trac.ffmpeg.org/wiki/Capture/PulseAudio).

To see input levels and clap rejection reasons while waiting for a double clap, use the Ruby helper:

```
ruby pector.rb onclap "echo clap detected"
```

## pector for coding agents

`tools/pector-agent` is a configurable wrapper for using a double clap to run local coding-agent commands such as `codex open`, `claude`, `opencode`, or `clu open`. It keeps user preferences in `~/.config/pector/agent.yml` so agents can safely customize profiles, microphone settings, thresholds, cooldowns, and confirmation prompts.

Create the default config and check the local setup:

```
tools/pector-agent init
tools/pector-agent check
```

Start listening with the active profile:

```
tools/pector-agent listen
```

Useful customization commands:

```
tools/pector-agent profile list
tools/pector-agent profile use claude
tools/pector-agent profile create clu-open clu open
tools/pector-agent set trigger.max_clap_gap_seconds 0.65
tools/pector-agent set --profile coding action.confirm_before_run true
tools/pector-agent calibrate 12
```

For agent discovery, this repository includes a portable skill at `.agents/skills/pector-clap`. Agents that understand `SKILL.md`-style skills can use it to initialize, configure, and run pector. To make it available globally, copy that folder to the agent skill location you use, for example `~/.agents/skills/pector-clap`, `~/.claude/skills/pector-clap`, or `~/.config/opencode/skills/pector-clap`.

Another use is of pector is to execute commands on double clap. The following code snippet is used to commit code to a repository by executing a set of commands after receiving a clap. The `bin/pector_c on clap` part waits until a double clap is received. The following pushes code to github when a double clap is heard.

```
alias microphone="ffmpeg -hide_banner -loglevel panic  -f avfoundation -i 'none:default' -ac 1 -ar 16000 -f f32le -acodec pcm_f32le pipe:1"
while true
do
  microphone | bin/pector_c on clap
  git add .
  git commit -m "Code commit on double clap"
  git push origin
done
```

The video below shows how to commit code by clapping. It helps to enable the audio.

https://github.com/JorenSix/pector/assets/60453/161915a6-2fbb-4f45-9973-37fff5f0d99b



There is also a [`build.zig`](build.zig) file which allows pector to be compiled with zig. With zig installed:

```
git clone 
cd pector
zig build
file zig-out/bin/pector_c
```

The main advantage is to crosscompile pector for e.g. Windows or other systems. The following allows to compile an exe. Other systems can be targeted in a similar way.

```
zig build -Dtarget=x86_64-windows-gnu
file zig-out/bin/pector_c.exe
#zig-out/bin/pector_c.exe: PE32+ executable (console) x86-64, for MS Windows
```

## pector on embedded devices

pector has an [example Arduino patch](ESP32/clap_detector/clap_detector.ino). The example is build for an ESP32 microcontroller with a digital MEMS microphone. The MEMS microphone audio is read through an I2S bus, a standard way to communicate with audio devices.

There is a [helper script](ESP32/setup_arduino_patch.rb) to setup a new Arduino project. The helper script needs a folder name and a skeleton is created automatically. The skeleton can be opened in the Arduino IDE or similar tools.

```
cd ESP32
ruby setup_arduino_patch.rb my_new_clap_detector
```

## pector in the browser

pector works in the browser via WebAssembly. The `Makefile` contains build instructions for an emscripten version of pector. This can be called in a Web Audio API `Audio Worklet`. 

For a live demo see the [clap detection in the browser demo](https://0110.be//attachment/cors/2023.10.clap-demo/index.html).


![Clap detection in the browser](media/clap_detection_browser.png)

## Contributing to pector

Please do use the issue tracker or send in merge requests or fork! Small disclaimer: only [commits triggered by double claps](#pector-on-traditional-computers) will be accepted. 

## pector credits

pector is written by Joren Six

pector uses [PFFFT](https://bitbucket.org/jpommier/pffft) by Julien Pommier. Some code in the precussion detection algorithm is based on TarsosDSP, by Joren Six, which is again based on aubio.
