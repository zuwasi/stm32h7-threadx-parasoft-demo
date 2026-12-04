# STM32H7 + ThreadX Safety Pipeline Demo (ESL)

A public, self-contained demonstration built for Skapion of a complete
embedded-safety development pipeline on a realistic stack:

**STM32H7-class Cortex-M7 firmware with Azure/Eclipse ThreadX, built with GCC,
analyzed and unit-tested with Parasoft C/C++test, built and smoke-run in QEMU,
scanned for SBOM and CVEs with ESL SBOMator, published to Sonatype Nexus OSS,
all wired together in one GitHub Actions pipeline.**

This is the pipeline Skapion does not have yet. Everything in it runs on the
components Skapion told us about: Eclipse-based IDE (Parasoft C/C++test
Professional integrates into Eclipse CDT), GCC, STM32H7 MCU, ThreadX RTOS,
open-source components, and a future need for unit testing, code coverage and
safety-standard readiness (MIL-STD-882E direction).

```
      developer (Eclipse CDT + Parasoft C/C++test Professional)
                                  |
                GitHub / GitHub Actions (self-hosted runner)
                                  |
   +------------------------------+------------------------------+
   |                              |                              |
   v                              v                              v
 ARM GCC build                 Parasoft C/C++test              ESL SBOMator
 both targets                  MISRA C 2023 static             source SBOM,
 QEMU smoke run                unit tests + coverage           CVE scan, HTML report
 (mps2-an500, Cortex-M7)       (host, MSVC harness)
   |                              |                              |
   +------------------------------+------------------------------+
                                  v
                        Sonatype Nexus OSS (raw)
          firmware .elf | SBOMs | Parasoft reports, per build
```

## What is real and what is simulated

- The firmware is built on the same stack Skapion described: ThreadX kernel
  (Eclipse ThreadX, MIT) on an ARM Cortex-M7, in the project organization of
  [STMicroelectronics/x-cube-azrtos-h7](https://github.com/STMicroelectronics/x-cube-azrtos-h7)
  (application + RTOS + board support), with a bare-metal Cortex-M7 startup and
  an air-defence demo application (sensor plausibility, track estimation, threat
  evaluation, mission state machine) running as four ThreadX threads.
- **QEMU does not model the STM32H7.** The QEMU run uses the official
  `mps2-an500` machine, which is an ARM Cortex-M7 with the same instruction
  set as the STM32H743. The application code and the ThreadX kernel are the
  same source files compiled for both targets; only the board-support package
  differs. The `stm32h743` build target produces the real-target image.
- Parasoft unit tests and coverage run on the host (MSVC) against the same
  portable application sources the firmware uses. Auto-generated and
  hand-authored test suites are both included.
- Static analysis runs MISRA C 2023 via Parasoft C/C++test Professional 2026.1,
  licensed from a local Parasoft DTP server.

## Intentional defects

The demo ships with four seeded defects so the audience sees the tools catch
real problems. See [docs/DEMO_FINDINGS.md](docs/DEMO_FINDINGS.md) for the list
and the suggested live-demo flow (run red, fix, run green).

## Repository layout

```
firmware/                 STM32H7/ThreadX firmware (ARM GCC)
  app/                    portable application modules (what Parasoft tests)
  board/mps2-an500/       QEMU board support (semihosting console, SysTick)
  board/stm32h743-nucleo/ real-target board support (reference build)
  threadx/                vendored Eclipse ThreadX kernel (MIT)
host_tests/               Visual Studio solution for Parasoft unit testing
parasoft/                 scripts that drive cpptestcli from any machine
ci/                       pipeline steps (build, SBOM, Nexus publish)
docs/DEMO_FINDINGS.md     the seeded defects and the demo flow
```

## Running the pipeline locally

Requirements: WSL (or Linux) with `arm-none-eabi-gcc` and `qemu-system-arm`,
Python 3 with the SBOMator CLI, Docker for Nexus, and a Windows machine with
Parasoft C/C++test Professional and a DTP server for the Parasoft steps.

```bash
# firmware build + QEMU smoke run
bash ci/build.sh

# Parasoft (Windows)
parasoft\run_static_analysis.bat
parasoft\run_unit_tests.bat

# SBOM + CVE
bash ci/run_sbom.sh

# publish to Nexus
NEXUS_PASSWORD=... bash ci/push_nexus.sh
```

## License

MIT for this repository's own code. The vendored ThreadX kernel keeps its own
MIT license (`firmware/threadx/LICENSE-ThreadX.txt`). The application structure
follows the STMicroelectronics X-CUBE-AZRTOS-H7 organization; no ST source
files are copied into this repository.
