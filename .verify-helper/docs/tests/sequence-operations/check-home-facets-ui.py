"""Browser regression for the rendered homepage (built Jekyll output or preview).

Serve the site and pass its root URL. Requires Python Playwright and Chromium:
python check-home-facets-ui.py http://127.0.0.1:8000/eezCPLibrary/ --browser /path/to/chromium
"""
import argparse
import re
from urllib.parse import parse_qs, urlsplit

from playwright.sync_api import sync_playwright


def inspect_page(browser, url, width):
    page = browser.new_page(viewport={"width": width, "height": 844})
    page.set_default_timeout(60_000)
    errors = []
    requested_index = []
    requested_guides = []
    page.on("pageerror", lambda err: errors.append(str(err)))
    page.on("request", lambda request: requested_index.append(request.url)
            if "/assets/search-index.json" in request.url else None)
    page.on("request", lambda req: requested_guides.append(req.url)
            if "/assets/catalog-guides.json" in req.url else None)
    # The status badge's remote API is not part of this search regression.
    page.route("https://api.github.com/**", lambda route: route.fulfill(json={"workflow_runs": []}))

    def kind(name):
        return page.locator(f'[data-filter-group="kind"][data-filter-value="{name}"]')

    def category(name):
        return page.locator(f'[data-filter-group="category"][data-filter-value="{name}"]')

    def count(name):
        return int(page.locator(f'[data-visible-count="{name}"]').inner_text())

    def result_count():
        return int(page.locator("#result-count").inner_text())

    def visible_ids():
        return page.locator("[data-library-card]:visible").evaluate_all("(nodes) => [...new Set(nodes.map(n => n.dataset.kind))]")

    def filters_open():
        toggle = page.locator("#filter-toggle")
        if toggle.is_visible() and toggle.get_attribute("aria-expanded") == "false":
            toggle.click()

    with page.expect_response(lambda r: urlsplit(r.url).path.endswith("/assets/catalog-index.json")) as response:
        page.goto(url, wait_until="domcontentloaded")
    catalog = response.value.json()
    page.wait_for_function("document.querySelector('[data-kind-count=problem]').textContent !== ''")
    catalog_count = len(catalog["operations"])
    cards = catalog["cards"]
    judge_count = len({key for _, _, kind_, _, _, _, examples in cards if kind_ == "library"
                      for key in (examples or {}) if re.fullmatch(r"[a-z][a-z0-9_]*", key)})
    assert catalog_count > 0 and judge_count > 0
    assert kind("all").get_attribute("aria-pressed") == "true"
    assert count("problem") == catalog_count + judge_count
    assert result_count() == len(cards) + catalog_count + judge_count
    assert result_count() == sum(count(name) for name in ("library", "problem", "verification"))
    assert len({row[0] for row in cards}) == len(cards)
    for prefix, expected in (("tests/", "verification"), ("benchmarks/", "verification"), ("IO/", "library")):
        assert {row[2] for row in cards if row[0].startswith(prefix)} == {expected}
    assert page.locator("[data-library-card]").count() == 48
    assert not requested_guides and not requested_index, "landing must only fetch the small catalog"
    # Only authored file guides have a statement; named operation headers
    # may legitimately have no library-card summary, like the old homepage.
    for path_, caption in page.locator("#library-grid [data-library-card]").evaluate_all(
        "nodes => nodes.map(n => [n.dataset.path,n.querySelector('.guide-problem')?.textContent || ''])"
    ):
        assert caption == catalog["preview"]["cards"].get(path_, [""])[0]
    assert page.locator("#problem-grid .guide-problem").count() > 0

    page.locator('[name="search-mode"][value="title"]').check()
    for facet in ("library", "verification"):
        kind(facet).click()
        assert page.locator(f"#{facet}-grid [data-library-card]").count() == 48
        page.locator(f"#{facet}-more").click()
        assert page.locator(f"#{facet}-grid [data-library-card]").count() == 96
        assert page.evaluate(f"document.activeElement === document.querySelector('#{facet}-grid').children[48]")
    assert not requested_guides and not requested_index, "title-only browsing is compact only"

    # The full problem corpus is searchable, but never all thousands of DOM
    # cards at once; the count is for the entire result set.
    kind("problem").click()
    assert visible_ids() == ["problem"]
    assert result_count() == catalog_count + judge_count
    assert page.locator("#problem-grid .problem-card").count() == 48
    page.locator("#problem-more").click()
    assert page.locator("#problem-grid .problem-card").count() == 96
    assert result_count() == catalog_count + judge_count

    page.locator('[name="search-mode"][value="guide"]').check()
    query = page.locator("#library-search")
    def enter_query(value):
        query.fill(value)
        page.wait_for_function("value => (new URL(location.href).searchParams.get('q') || '') === value", arg=value)
        page.wait_for_function("document.querySelector('#result-count').textContent !== '…'")

    enter_query("CF1671D")
    target = page.locator('[data-problem-id="insert-required-values-least-variation"]')
    assert target.is_visible()
    assert urlsplit(target.get_attribute("href")).path.endswith("/daily/algorithm/RequiredInsertVariation.hpp.html")
    assert kind("problem").get_attribute("aria-pressed") == "true"
    assert parse_qs(urlsplit(page.url).query)["q"] == ["CF1671D"]
    assert parse_qs(urlsplit(page.url).query)["kind"] == ["problem"]

    # Type facet, title mode, broad topic, and tier coexist. The deep link
    # restores all of them, including the mobile collapsible category panel.
    page.locator('[name="search-mode"][value="title"]').check()
    assert target.is_visible(), "an authored contest ID also belongs to problem title/number mode"
    enter_query("https://codeforces.com/problemset/problem/1671/D")
    assert target.is_visible()
    enter_query("insert-required-values-least-variation")
    assert target.is_visible()
    page.locator('[data-topic-value="sequence"]').click()
    filters_open()
    category("daily").click()
    assert target.is_visible()
    params = parse_qs(urlsplit(page.url).query)
    assert params["kind"] == ["problem"] and params["mode"] == ["title"]
    assert params["topic"] == ["sequence"] and params["category"] == ["daily"]
    page.reload(wait_until="domcontentloaded")
    page.wait_for_function("document.querySelector('[data-kind-count=problem]').textContent !== ''")
    assert target.is_visible()
    assert kind("problem").get_attribute("aria-pressed") == "true"
    assert category("daily").get_attribute("aria-pressed") == "true"
    assert page.locator('[data-topic-value="sequence"]').get_attribute("aria-pressed") == "true"
    assert page.locator('[name="search-mode"][value="title"]').is_checked()
    assert query.input_value() == "insert-required-values-least-variation"
    page.locator('[name="search-mode"][value="full"]').check()
    target.wait_for(state="visible")
    assert not requested_index, "problem-only search shouldn't fetch C++"

    # Switching back to libraries keeps a compatible topic/category filter.
    page.locator('[name="search-mode"][value="guide"]').check()
    enter_query("CF1671D")
    kind("library").click()
    assert page.locator('[data-library-card][data-path="daily/algorithm/RequiredInsertVariation.hpp"]:visible').count() == 1
    assert visible_ids() == ["library"]
    assert category("daily").get_attribute("aria-pressed") == "true"

    # A Library Checker problem associated with daily and fast is one result;
    # it is visible under either tier and shows the matching library path.
    filters_open()
    page.locator("#filter-reset").click()
    kind("problem").click()
    page.locator('[name="search-mode"][value="title"]').check()
    enter_query("point_add_range_sum")
    judge = page.locator('[data-problem-source="judge"][data-problem-id="point_add_range_sum"]')
    assert judge.count() == 1 and judge.is_visible()
    assert judge.get_attribute("href") == "https://judge.yosupo.jp/problem/point_add_range_sum"
    filters_open()
    category("fast").click()
    assert judge.is_visible() and judge.get_attribute("data-category").startswith("fast/")
    assert judge.get_attribute("data-path").startswith("fast/")
    judge_status = judge.get_attribute("data-status")
    page.locator(f'[data-filter-group="status"][data-filter-value="{judge_status}"]').click()
    assert judge.is_visible()
    assert parse_qs(urlsplit(page.url).query)["status"] == [judge_status]
    page.locator('[data-filter-group="status"][data-filter-value="all"]').click()

    # Tests remain a separate result kind; selecting them clears unsupported
    # library/problem categories, leaving the existing filename search usable.
    kind("verification").click()
    enter_query("yosupo-daily-point-add-range-sum.test.cpp")
    assert page.locator('[data-path="verify/verify-yosupo-ds/yosupo-daily-point-add-range-sum.test.cpp"]:visible').count() == 1
    assert visible_ids() == ["verification"]

    # Library full-text/code search remains available and fetches the index
    # only now. Reset also clears all URL parameters owned by search.
    filters_open()
    page.locator("#filter-reset").click()
    kind("library").click()
    page.locator('[name="search-mode"][value="full"]').check()
    enter_query("namespace lattice")
    page.wait_for_function("""document.querySelector('[data-path="fast/geometry/lattice.hpp"]')?.hidden === false &&
      document.querySelector('#search-index-status').parentElement.hidden""")
    assert requested_index
    assert visible_ids() == ["library"]
    filters_open()
    page.locator("#filter-reset").click()
    assert not (set(parse_qs(urlsplit(page.url).query)) & {"q", "kind", "category", "mode", "status", "topic", "child"})
    assert kind("all").get_attribute("aria-pressed") == "true"
    # Simulate three rapid keystrokes in one task. Until the timer runs, the
    # previous URL/result stays put, then only the final query is applied.
    assert page.evaluate("""() => {
      const input = document.querySelector('#library-search');
      for (const q of ['m','ms','mst']) {
        input.value = q;
        input.dispatchEvent(new InputEvent('input', {bubbles:true, inputType:'insertText'}));
      }
      return !new URL(location.href).searchParams.has('q');
    }""")
    page.wait_for_function("new URL(location.href).searchParams.get('q') === 'mst'")
    assert page.locator('[data-result-section="library"] [data-library-card]:not([hidden])').first.get_attribute("data-path") == "daily/graph/KruskalForest.hpp"
    # Enter flushes a queued query synchronously; clearing likewise never
    # leaves the previous search active or a stale timer overwriting results.
    assert page.evaluate("""() => {
      const input = document.querySelector('#library-search');
      input.value = 'RMQ';
      input.dispatchEvent(new InputEvent('input', {bubbles:true, inputType:'insertText'}));
      input.dispatchEvent(new KeyboardEvent('keydown', {bubbles:true, key:'Enter'}));
      return new URL(location.href).searchParams.get('q') === 'RMQ';
    }""")
    assert page.evaluate("""() => {
      const input = document.querySelector('#library-search');
      input.value = '';
      input.dispatchEvent(new InputEvent('input', {bubbles:true, inputType:'deleteContentBackward'}));
      return !new URL(location.href).searchParams.has('q');
    }""")
    # IME intermediate sequences must not mutate the URL or trigger ranking.
    assert page.evaluate("""() => {
      const input = document.querySelector('#library-search');
      input.dispatchEvent(new CompositionEvent('compositionstart', {bubbles:true}));
      input.value = '回文';
      input.dispatchEvent(new InputEvent('input', {bubbles:true, isComposing:true}));
      input.dispatchEvent(new KeyboardEvent('keydown', {key:'Enter', isComposing:true, bubbles:true}));
      return !new URL(location.href).searchParams.has('q');
    }""")
    page.locator("#library-search").dispatch_event("compositionend")
    page.wait_for_function("new URL(location.href).searchParams.get('q') === '回文'")
    assert page.evaluate("document.documentElement.scrollWidth <= innerWidth + 1"), "horizontal overflow"
    assert not errors, errors
    page.close()
    print(f"PASS Chromium {width}px: {catalog_count} operations + {judge_count} judge problems; facets, counts, URL, pagination, title and full-text")


def inspect_delayed(browser, url):
    """Real navigation with delayed/rejected fetches: no lost typing or fake zeroes."""
    page = browser.new_page()
    page.route("https://api.github.com/**", lambda route: route.fulfill(json={"workflow_runs": []}))
    page.set_default_timeout(30000)
    errors = []
    page.on("pageerror", lambda err: errors.append(str(err)))
    # Delay only the site's fetch promises, not HTML/DOMContentLoaded: this
    # works both with a static local server and GitHub Pages.
    page.add_init_script("""(() => {
      const fetch_ = window.fetch.bind(window);
      const first = new Set();
      window.releaseCatalogRequest = {};
      window.fetch = (url, ...opts) => {
        const name = new URL(url, location.href).pathname.split('/').pop();
        if (!['catalog-index.json','catalog-guides.json'].includes(name) || first.has(name))
          return fetch_(url,...opts);
        first.add(name);
        return new Promise(resolve => {
          window.releaseCatalogRequest[name] = () => resolve(new Response('', {status:503}));
        });
      };
    })()""")
    page.goto(url + "?mode=title&q=old", wait_until="domcontentloaded")
    query = page.locator("#library-search")
    assert query.input_value() == "old"
    assert 0 < page.locator("#library-grid a:visible").count() <= 48
    query.fill("mst")
    page.evaluate("window.releaseCatalogRequest['catalog-index.json']()")
    page.locator("#catalog-retry").wait_for(state="visible")
    assert query.input_value() == "mst"
    page.locator("#catalog-retry").click()
    page.wait_for_function("new URL(location.href).searchParams.get('q') === 'mst'")
    assert page.locator("#result-count").inner_text().isdigit()
    page.locator('[name="search-mode"][value="guide"]').check()
    assert page.locator("#result-count").inner_text() == "…"
    assert page.locator("#dashboard-empty").is_hidden()
    page.evaluate("window.releaseCatalogRequest['catalog-guides.json']()")
    page.locator("#search-index-retry").wait_for(state="visible")
    assert page.locator("#dashboard-empty").is_hidden()
    page.locator("#search-index-retry").click()
    page.wait_for_function("document.querySelector('#result-count').textContent !== '…'")
    assert page.locator("#library-grid a").first.get_attribute("data-path") == "daily/graph/KruskalForest.hpp"
    assert not errors, errors
    page.close()
    print("PASS delayed/failed compact and guide requests, navigable fallback, pre-load typing and retry")


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("url")
    parser.add_argument("--browser")
    args = parser.parse_args()
    with sync_playwright() as playwright:
        options = {"executable_path": args.browser} if args.browser else {}
        browser = playwright.chromium.launch(**options)
        for width in (390, 1280):
            inspect_page(browser, args.url, width)
        inspect_delayed(browser, args.url)
        browser.close()
