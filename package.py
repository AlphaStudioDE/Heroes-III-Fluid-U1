"""Stage only the trusted engine. USB assets remain outside the package."""
import hashlib, json, os, re, shutil, subprocess, tempfile
from pathlib import Path
base = Path(__file__).resolve().parent
out = Path(tempfile.mkdtemp(prefix="heroes3-",dir=Path.cwd()))
engine,lib = out/"engine",out/"lib"
lib.mkdir()
(out/"bin").mkdir()
shutil.copy2("launch",out/"bin/game")
shutil.copytree(base/"Heroes III/defaults",out/"defaults")
shutil.copytree("build/bin",engine,ignore=shutil.ignore_patterns("*.a"))
for name in ["config","Mods"]:
    shutil.copytree(Path("src")/name,engine/name,dirs_exist_ok=True)
from configure_ai import configure
configure(out)
paths=[Path("sysroot")/d/"aarch64-linux-gnu" for d in ("usr/lib","lib")]
paths.append(paths[0]/"pulseaudio")
system=set("libEGL.so.1 libGLESv2.so.2 libc.so.6 libm.so.6 libdl.so.2 libpthread.so.0 librt.so.1 ld-linux-aarch64.so.1 libresolv.so.2".split())
pending=[out/"bin/game",engine/"vcmiclient",engine/"vcmiserver",*engine.rglob("*.so*")]
seen=set()
used=set()
while pending:
    p=pending.pop()
    if p in seen: continue
    seen.add(p)
    info=subprocess.check_output(["readelf","-h","-d","-V",p],text=True,env=dict(os.environ,LC_ALL="C"))
    if "AArch64" not in info: raise ValueError(p)
    if any((int(x),int(y))>(2,38) for x,y in re.findall(r"GLIBC_(\d+)\.(\d+)",info)): raise ValueError(f"ABI too new: {p}")
    for name in re.findall(r"\(NEEDED\).*?\[(.*?)\]",info):
        if name in system:
            used.add(name)
            continue
        if (engine/name).exists() or (lib/name).exists(): continue
        dep=next((d/name for d in paths if (d/name).is_file()),None)
        if not dep or not dep.resolve().is_relative_to(Path("sysroot").resolve()): raise FileNotFoundError(name)
        shutil.copy2(dep,lib/name)
        pending.append(lib/name)
for p in seen:
    subprocess.run(["aarch64-linux-gnu-strip","--strip-unneeded",p],check=True)
(out/"system-libs.txt").write_text("\n".join(sorted(used))+"\n")
(out/"SHA256SUMS").write_text("".join(f"{hashlib.sha256(p.read_bytes()).hexdigest()}  {p.relative_to(out)}\n" for p in sorted(out.rglob("*")) if p.is_file()))
print("Staged engine (adapter required)",out,len(seen),"ELFs")

