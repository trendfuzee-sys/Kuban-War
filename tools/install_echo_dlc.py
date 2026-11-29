"""Install the first DLC menu and generate a local poster from its supplied video."""
import pathlib
import subprocess
import sys
import zipfile

def install_echo_dlc(html):
    html = pathlib.Path(html)
    module = pathlib.Path(__file__).with_name("dlc_echo_menu.js")
    subprocess.run(["node", "--check", str(module)], check=True)
    page = html.read_text(encoding="utf-8")
    start = page.index("function homeMarkup(){")
    end = page.index("menu=function(tb='home')", start)
    home = page[start:end]
    # Main-menu still artwork is part of the update overlay; fail rather than ship a missing image.
    background = html.parent / "img/menu_landscape.png"
    with background.open("rb") as f:
        header = f.read(24)
    if len(header) != 24 or header[:8] != b"\x89PNG\r\n\x1a\n" or header[12:16] != b"IHDR":
        raise RuntimeError("Invalid main menu PNG")
    import re
    import base64
    # Embed the local artwork in the HTML as well: the launcher need not resolve
    # a separate asset URL for the main-menu background.
    encoded = base64.b64encode(background.read_bytes()).decode("ascii")
    still = '<img class="kw-home-still" aria-hidden="true" alt="" draggable="false" src="data:image/png;base64,' + encoded + '" style="position:absolute!important;inset:0!important;width:100%!important;height:100%!important;max-width:none!important;max-height:none!important;object-fit:cover!important;object-position:center!important;display:block!important;opacity:1!important;visibility:visible!important;z-index:0!important;pointer-events:none!important;filter:none!important;transform:none!important">'
    home, count = re.subn(r'<video class="landscape-motion"[^>]*>.*?</video>', lambda _: still, home, flags=re.S)
    if count != 1:
        raise RuntimeError("Unexpected main menu video structure")
    locked = '<article class="dlc-card" aria-disabled="true">'
    if home.count(locked) != 2:
        raise RuntimeError("Unexpected DLC card structure")
    home = home.replace(locked, '<article class="dlc-card kw-echo-card" role="button" tabindex="0" aria-haspopup="dialog" aria-label="Открыть дополнение Эхо мёртвого моря" data-kw-echo>', 1)
    home = home.replace('<small>Скоро</small>', '<small>1 открыто</small>', 1)
    home = home.replace('<span class="dlc-badge">Скоро будет доступно</span>', '<span class="dlc-badge">Открыть дополнение</span>', 1)
    home = home.replace('Дополнения уже отмечены в меню и откроются позже отдельными кампаниями.', 'Выберите дополнение, чтобы открыть его отдельное меню.', 1)
    if home.count("data-kw-echo") != 1 or home.count(locked) != 1:
        raise RuntimeError("Only the first DLC must be open")
    page = page[:start] + home + page[end:]
    if page.count("</body>") != 1 or "KW_ECHO_DLC_MENU_V1" in page:
        raise RuntimeError("Unexpected DLC script state")
    script = module.read_text(encoding="utf-8")
    if "</script" in script.lower():
        raise RuntimeError("Unsafe embedded script")
    page = page.replace("</body>", "<script>\n" + script + "\n</script>\n</body>", 1)
    campaign = pathlib.Path(__file__).with_name("dlc_echo_campaign.js")
    subprocess.run(["node", "--check", str(campaign)], check=True)
    page = page.replace("</body>", "<script>\n" + campaign.read_text(encoding="utf-8") + "\n</script>\n</body>", 1)
    polish = pathlib.Path(__file__).with_name("front_menu_polish.css").read_text(encoding="utf-8")
    page = page.replace("</body>", "<style>\n" + polish + "\n</style>\n</body>", 1)
    assets = html.parent / "img/dlc"
    archive = pathlib.Path(__file__).resolve().parent.parent / "game-update" / "undead-art.zip"
    if archive.is_file():
        expected = {k + ".webp" for k in ("eston", "citadel", "crypt", "altar", "obelisk", "grave", "dock")}
        with zipfile.ZipFile(archive) as z:
            if len(z.namelist()) != len(expected) or set(z.namelist()) != expected or sum(i.file_size for i in z.infolist()) > 8*1024*1024:
                raise RuntimeError("Invalid undead art bundle")
            target = assets / "undead"
            target.mkdir(parents=True, exist_ok=True)
            for name in sorted(expected):
                data = z.read(name)
                if data[:4] != b"RIFF" or data[8:12] != b"WEBP":
                    raise RuntimeError("Invalid undead WebP: " + name)
                (target / name).write_bytes(data)
        page = page.replace("</body>", '<script>window.KWDialoguePortraits=window.KWDialoguePortraits||{};window.KWDialoguePortraits.eston={portraits:{neutral:"img/dlc/undead/eston.webp"}};</script>\n</body>', 1)
        print("Undead art installed:", len(expected), "images")
    else:
        print("Undead art bundle not supplied; using fallback graphics")
    video = assets / "echo_dead_sea_motion.mp4"
    if not video.is_file():
        raise RuntimeError("Upload echo_dead_sea_motion.mp4 to game-update/files/resources/app/game/img/dlc")
    with video.open("rb") as f:
        header = f.read(12)
    if len(header) < 12 or header[4:8] != b"ftyp":
        raise RuntimeError("Invalid DLC MP4")
    poster = assets / "echo_dead_sea_poster.jpg"
    subprocess.run(["ffmpeg", "-nostdin", "-v", "error", "-y", "-i", str(video), "-map", "0:v:0", "-frames:v", "1", "-q:v", "3", str(poster)], check=True)
    if not poster.is_file() or poster.stat().st_size == 0:
        raise RuntimeError("DLC poster extraction failed")
    html.write_text(page, encoding="utf-8")
    print("Echo DLC installed:", video.stat().st_size, "video bytes")

if __name__ == "__main__":
    install_echo_dlc(sys.argv[1])
