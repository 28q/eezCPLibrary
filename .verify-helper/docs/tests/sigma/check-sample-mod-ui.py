"""Manual browser regression: python check-sample-mod-ui.py [path/to/chromium]."""
from functools import partial
from http.server import SimpleHTTPRequestHandler, ThreadingHTTPServer
from pathlib import Path
from threading import Thread
import sys
import json
import subprocess

from playwright.sync_api import sync_playwright

root = Path(__file__).resolve().parents[2] / "static"
fixture = json.loads(subprocess.check_output(["node", "-e", "console.log(JSON.stringify(require(process.argv[1])))", str(Path(__file__).with_name("matching-example-fixture.cjs").resolve())]))
class Handler(SimpleHTTPRequestHandler):
    def log_message(self, *args): pass

server = ThreadingHTTPServer(("127.0.0.1", 0), partial(Handler, directory=str(root)))
Thread(target=server.serve_forever, daemon=True).start()
try:
    with sync_playwright() as pw:
        opts = {"executable_path": sys.argv[1]} if len(sys.argv) > 1 else {}
        browser = pw.chromium.launch(**opts)
        for width in [390, 1280]:
            page = browser.new_page(viewport={"width": width, "height": 844})
            errors = []
            page.on("pageerror", lambda e: errors.append(str(e)))
            page.goto(f"http://127.0.0.1:{server.server_port}/sigma/")
            by_id = lambda id_: page.locator("#"+id_)
            by_id("sigma-data-source").click()
            original = by_id("sample-data").input_value()
            preset = page.locator('[data-sample-mod-preset="998244353"]')
            preset.click()
            assert preset.get_attribute("aria-pressed") == "true"
            assert by_id("sample-mod").input_value() == "998244353"
            assert by_id("sample-data").input_value() == original
            by_id("sample-mod").fill("12");by_id("sample-calculate").click()
            assert by_id("sample-mod").evaluate("e=>e===document.activeElement")
            assert "素数" in by_id("sample-mod-status").inner_text()
            by_id("sample-mod").fill("101")
            # In a narrow viewport every quick-choice button stays on screen.
            assert preset.evaluate("e=>e.getBoundingClientRect().right<=innerWidth")
            assert page.locator('[data-sample-example="matching-mod"]').count() == 0
            assert page.locator('#matching-example-help').count() == 0
            page.locator('[data-sample-example="motzkin-mod"]').click()
            by_id("sigma-restore-sample-example").click()
            assert by_id("sample-data").input_value()==original
            assert by_id("sample-format").input_value()=="pairs"
            assert by_id("sample-mod").input_value()=="101"
            # No special UI for this regression: enter the data exactly as a user would.
            by_id("sample-format").select_option("values")
            by_id("sample-start").fill(str(fixture["start"]))
            by_id("sample-mod").fill(str(fixture["modulus"]))
            by_id("sample-data").fill("\n".join(map(str, fixture["values"])))
            by_id("sample-calculate").click()
            page.wait_for_function("document.querySelector('#sample-predictions').textContent.includes('a(77)') && !document.querySelector('#sample-calculate').disabled")
            page.reload()
            assert by_id("sample-format").input_value()=="values"
            assert by_id("sample-start").input_value()=="2"
            assert by_id("sample-mod").input_value()=="998244353"
            by_id("sample-calculate").click()
            page.wait_for_function("document.querySelector('#sample-predictions').textContent.includes('a(77)')")
            assert "mod 998244353" in by_id("sample-notice").inner_text()
            by_id("sample-format").select_option("table-3")
            assert not by_id("sample-mod-controls").is_visible()
            assert not errors, errors
            page.close()
        browser.close()
finally:
    server.shutdown()
print("PASS Chromium: preset, field validation, manual 75-term inference, undo, reload, mobile, worker")
