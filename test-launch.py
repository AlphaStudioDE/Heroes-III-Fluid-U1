import os,subprocess,tempfile
from pathlib import Path
with tempfile.TemporaryDirectory() as d:
    p=Path(d)
    for name in ["root/Data","root/Maps","rt/engine","rt/defaults","save"]:
        (p/name).mkdir(parents=True)
    (p/"rt/defaults/settings.json").write_text("{}")
    stub=p/"rt/engine/vcmiclient"
    stub.write_text("#!/bin/sh\ntest \"$1\" = --nointro && test \"$2\" = --disable-video && test \"$SDL_AUDIODRIVER\" = dummy\n")
    stub.chmod(0o755)
    exe=p/"launch"
    subprocess.run(["gcc","-Wall","-Werror","-std=c11","launch.c","-o",exe],check=True)
    env=dict(U1_GAME_ROOT=str(p/"root"),U1_GAME_RUNTIME=str(p/"rt"),U1_GAME_SAVE=str(p/"save"),DOOM_U1_DATA_FD="4")
    def run():return subprocess.run([exe],env=env).returncode
    assert run()==0
    config=p/"save/vcmi/settings.json"
    assert config.read_text()=="{}"
    config.write_text("custom")
    assert run()==0 and config.read_text()=="custom"
    link=p/"save/vcmi/Data"
    link.unlink()
    link.write_text("mine")
    assert run()!=0 and link.read_text()=="mine"
    print("PASS first start, restart, settings and file preservation")

