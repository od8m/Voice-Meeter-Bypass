<h1 align="center">VoiceMeeter Activator</h1>

![-----------------------------------------------------](https://raw.githubusercontent.com/andreasbm/readme/master/assets/lines/rainbow.png)

# Simple VoiceMeeter activator
> This program starts Voicemeeter Potato with its registration check already taken care of, so the
> "About / Registration info..." popup and the 300 second "Still Evaluating" wait never show up.
> It patches the process **in memory**, so the exe on disk stays byte-for-byte original.
> Written for Voicemeeter Potato 3.1.3.0 (`voicemeeter8x64.exe`, x64) — the 32-bit build has its own offsets.

![-----------------------------------------------------](https://raw.githubusercontent.com/andreasbm/readme/master/assets/lines/rainbow.png)

<h2 align="center">How VoiceMeeter's licence check is structured</h2>

<p align="center">The whole check is one function with four conditions.<br>Pretty much explained on the screen.</p>

<p align="center">
  <img src="images/1.png" width="80%" height="80%">
</p>

<p align="center">All four have to pass before Voicemeeter considers itself licensed:<br>
the e-mail value exists, the serial value exists, the licence key validates, and the value kept at
<code>+0x1834</code> matches the serial number the challenge builder produced.<br>
Pass all four and it sets the licensed flags and returns 1.<br>
Fail any one and every branch jumps down to the trial path, which just returns 0.</p>

![-----------------------------------------------------](https://raw.githubusercontent.com/andreasbm/readme/master/assets/lines/rainbow.png)

<h2 align="center">What we patch</h2>

<p align="center">Since every failing check jumps to the same "not registered" block,<br>only those four jumps have to go away.</p>

<p align="center">
  <img src="images/2.png" width="70%" height="70%">
</p>

| RVA       | original          | patched            | what it was                     |
|-----------|-------------------|--------------------|---------------------------------|
| `0x229CC` | `74 6F`           | `90 90`            | `je`  — e-mail empty → fail     |
| `0x229D1` | `74 6A`           | `90 90`            | `je`  — serial empty → fail     |
| `0x229E0` | `83 F8 01 75 58`  | `B8 01 00 00 00`   | `cmp eax,1 ; jne` → `mov eax,1` |
| `0x229EC` | `75 4F`           | `90 90`            | `jne` — tick mismatch → fail    |

<p align="center">Eleven bytes in total, and the file on disk is never modified.<br>
The exe is started frozen (<code>CREATE_SUSPENDED</code>), the real image base is read from the PEB
(ASLR moves it around), the bytes are written with <code>WriteProcessMemory</code>, and then the process is resumed.<br>
That matters because Voicemeeter re-checks its own executable at startup — editing the file on disk
(even with a fixed PE checksum) makes it quit before the window appears.</p>

![-----------------------------------------------------](https://raw.githubusercontent.com/andreasbm/readme/master/assets/lines/rainbow.png)

<h2 align="center">Why a keygen isn't possible</h2>

<p align="center">The key is not calculated from your machine — it is an RSA-2048 signed certificate.</p>

<p align="center">
  <img src="images/3.png" width="80%" height="80%">
</p>

<p align="center">It is read from <code>HKCU</code>, loaded into bignums together with the public modulus baked into the exe,
and raised to the public exponent (<code>RSA_modexp</code>).<br>
The 256-byte result then has to be internally consistent: its last 64 bytes are a digest of the first 192,
and bytes 64…127 must equal the digest of <code>"VB-AUDIO Software - " + serial + e-mail + hardware string</code>.<br>
Making that pass needs the vendor's private key, so neutralising the four branches is the practical route —
which is exactly what this tool does.</p>

![-----------------------------------------------------](https://raw.githubusercontent.com/andreasbm/readme/master/assets/lines/rainbow.png)

## Build

Open `VoiceMeeterActivator.sln` in Visual Studio 2022 (x64) and press Build, or just run:

```
build.bat
```

The exe lands in `bin\Release\VoiceMeeterActivator.exe`.

## Usage

Run `VoiceMeeterActivator.exe`:

```
   [1] Patch   - activate Voicemeeter (no registration popup)
   [2] Revert  - restore the original exe and start it
```

It looks for `voicemeeter8x64.exe` / `voicemeeter8.exe` on every fixed drive, closes any running
Voicemeeter (they share one mutex), starts it frozen, applies the patch in memory and resumes it. A
pristine copy of the exe is kept in `%LOCALAPPDATA%\VoiceMeeterActivator` so "Revert" can undo
everything.

### The About box

Once the patched copy is running, the activator clicks the product name in the top left corner of the
window — that is Voicemeeter's own way of opening the **About / Registration info** box. It now reads
**ACTIVATED** instead of the trial countdown: press **OK** and the mixer is up front and ready.

VoiceMeeter paints its whole interface itself, so the box can only be opened the way a user would:
with a real mouse click on the skin (the pointer is put back where it was afterwards).

## Notes

- If Voicemeeter updates, the RVAs change and the patch has to be redone.
- 32-bit builds use different offsets (`voicemeeter8.exe`) — they are in `src/voicemeeter.cpp`.
- For personal use / research. Buy Voicemeeter if you use it — it's donationware and worth it.
