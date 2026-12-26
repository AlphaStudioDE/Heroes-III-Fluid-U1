# Heroes III on Fluid U1

Use the classic Complete edition. Select the folder containing Data and Maps. The ARM64 archive is for maintainers preparing the VCMI adapter. Players only need to bring their game data to a compatible build.

## Verify the download

Download [Heroes-III-Fluid-U1-arm64-lab.tar.gz](https://github.com/AlphaStudioDE/Heroes-III-Fluid-U1/releases/download/v0.1.1-arm64-lab/Heroes-III-Fluid-U1-arm64-lab.tar.gz) from the [release page](https://github.com/AlphaStudioDE/Heroes-III-Fluid-U1/releases/tag/v0.1.1-arm64-lab). Run one of these commands from the download directory and compare the result with the SHA-256 below.

```powershell
Get-FileHash -Algorithm SHA256 -LiteralPath '.\Heroes-III-Fluid-U1-arm64-lab.tar.gz'
```

```sh
sha256sum 'Heroes-III-Fluid-U1-arm64-lab.tar.gz'
```

```text
abe4b9e74eaca453c2d49faf9f7a296bf597c7ab65646062d64fee799e6d1124
```

## Before starting

Use a Fluid build with the matching Games adapter. The presence of the Games menu alone does not confirm compatibility. If the launcher does not recognize the folder, check the folder layout in the [setup guide](README.md) and confirm adapter support with the firmware maintainer. Keep the printer idle and leave the drive connected until Fluid returns.

The U1 integration tests used internal storage. Touchscreen registration from removable media, normal controller exit and save recovery still need a full test on the integrated firmware.
