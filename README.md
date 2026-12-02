<h1 align="center">VoiceMeeter Activator</h1>


We make a patch to Potato to bypass registration in memory — no "About/Registration" popup, no 300 second  wait. The exe on disk stays untouched, only the running process is patched. Written for Voicemeeter Potato 3.1.3.0 (`voicemeeter8x64.exe`, x64) — the 32-bit build has its own offsets.

-----------------------------------------------------

How Voicemeeter's licence check is structured
The whole check is one function with four conditions.
Pretty much explained on the screen.

<p align="center">
  <img src="images/1.png" width="80%" height="80%">
</p>

All four have to pass before Voicemeeter thinks it's licensed: the e-mail value exists, the serial value exists, the licence key is valid, and the value at `+0x1834` matches the serial the challenge builder made. Pass all four and it sets the licensed flags and returns 1. Fail any one and every branch jumps down to the trial path, which just returns 0

-----------------------------------------------------

What I patch
Since every failing check jumps to the same "not registered" block, only those four jumps have to go away.

<p align="center">
  <img src="images/2.png" width="70%" height="70%">
</p>

                          | RVA       | original          | patched            | what it was                     |
                          |-----------|-------------------|--------------------|---------------------------------|
                          | `0x229CC` | `74 6F`           | `90 90`            | `je`  — e-mail empty > fail     |
                          | `0x229D1` | `74 6A`           | `90 90`            | `je`  — serial empty > fail     |
                          | `0x229E0` | `83 F8 01 75 58`  | `B8 01 00 00 00`   | `cmp eax,1 ; jne` > `mov eax,1` |
                          | `0x229EC` | `75 4F`           | `90 90`            | `jne` — tick mismatch > fail    |
        
Eleven bytes in total, and the file on disk is never changed. The exe is started frozen, patched in memory, then resumed. This is needed because Voicemeeter re-checks its own exe at startup, so editing the file on disk makes it quit before the window shows up. (even with a fixed PE checksum) makes it quit before the window appears

-----------------------------------------------------

Why a keygen isn't possible
The key is not calculated from your machine — it is an RSA-2048 signed certificate.

<p align="center">
  <img src="images/3.png" width="80%" height="80%">
</p>

It's read from `HKCU` and checked against the public modulus baked into the exe. The license has to be a signature made from your serial, email, and hardware ID, and only the vendor's private key can produce one

-----------------------------------------------------

## Build

Open `VoiceMeeterActivator.sln` in Visual Studio 2022 (x64) and press Build, or just run:
