(function () {
  "use strict";

  const root = document.documentElement;
  const themeButton = document.getElementById("theme-toggle");
  const themeColor = document.querySelector('meta[name="theme-color"]');

  function applyTheme(theme) {
    root.dataset.theme = theme;

    if (themeColor) {
      themeColor.content = theme === "dark" ? "#10120f" : "#f2f1eb";
    }

    if (themeButton) {
      themeButton.textContent = theme === "dark" ? "☀" : "◐";
      themeButton.setAttribute(
        "aria-label",
        theme === "dark"
          ? "ライトテーマに切り替える"
          : "ダークテーマに切り替える"
      );
      themeButton.title =
        theme === "dark"
          ? "ライトテーマに切り替える"
          : "ダークテーマに切り替える";
    }
  }

  function currentTheme() {
    if (root.dataset.theme === "dark" || root.dataset.theme === "light") {
      return root.dataset.theme;
    }

    return window.matchMedia("(prefers-color-scheme: dark)").matches
      ? "dark"
      : "light";
  }

  applyTheme(currentTheme());

  if (themeButton) {
    themeButton.addEventListener("click", function () {
      const nextTheme = currentTheme() === "dark" ? "light" : "dark";
      applyTheme(nextTheme);

      try {
        localStorage.setItem("eezcp-library-theme", nextTheme);
      } catch (_) {
        // localStorageが使えなくてもテーマ切替自体は続行する
      }
    });
  }

  function setupVerifyStatus() {
    const link = document.getElementById("verify-status-link");
    const dot = document.getElementById("verify-status-dot");

    if (!link || !dot || !link.dataset.apiUrl) {
      return;
    }

    function showStatus(status, label) {
      dot.dataset.status = status;
      link.setAttribute(
        "aria-label",
        `Verify：${label}。ワークフローの実行状況を開く`
      );
      link.title = `Verify：${label}`;
    }

    fetch(link.dataset.apiUrl, {
      headers: { Accept: "application/vnd.github+json" }
    })
      .then(function (response) {
        if (!response.ok) {
          throw new Error(`GitHub API returned ${response.status}`);
        }
        return response.json();
      })
      .then(function (data) {
        const run = data.workflow_runs && data.workflow_runs[0];

        if (!run) {
          showStatus("unknown", "実行履歴なし");
          return;
        }

        if (run.status !== "completed") {
          showStatus("running", "実行中");
          return;
        }

        if (run.conclusion === "success") {
          showStatus("success", "成功");
          return;
        }

        if (["failure", "timed_out", "startup_failure", "action_required"].includes(run.conclusion)) {
          showStatus("failure", "失敗");
          return;
        }

        showStatus("unknown", run.conclusion === "cancelled" ? "キャンセル" : "状態不明");
      })
      .catch(function () {
        showStatus("unknown", "状態を取得できませんでした");
      });
  }

  function normalize(value) {
    return String(value ?? "").normalize("NFKC").toLowerCase().replace(/\s+/gu, " ").trim();
  }

  function buildCategoryTree(root, cards) {
    if (!root) return;
    const tree = new Map();

    for (const card of cards) {
      if (card.dataset.kind !== "library") continue;
      const parts = card.dataset.category.split("/").filter(Boolean);
      let nodes = tree;
      parts.forEach((label, index) => {
        if (!nodes.has(label)) {
          nodes.set(label, {
            label, path: parts.slice(0, index + 1).join("/"),
            children: new Map()
          });
        }
        const node = nodes.get(label);
        nodes = node.children;
      });
    }

    function categoryButton(node, label) {
      const button = document.createElement("button");
      button.type = "button";
      button.className = "filter-button category-button";
      button.dataset.filterGroup = "category";
      button.dataset.filterValue = node.path;
      button.textContent = label;
      if (label !== node.label) button.setAttribute("aria-label", node.path + " のすべて");
      button.setAttribute("aria-pressed", "false");
      return button;
    }

    function renderList(nodes, depth) {
      const list = document.createElement("ul");
      list.className = "category-list";
      for (const node of nodes) {
        const li = document.createElement("li");
        if (node.children.size) {
          const branch = document.createElement("details");
          branch.open = depth === 0;
          const summary = document.createElement("summary");
          summary.textContent = node.label;
          branch.append(summary);
          if (node.path) branch.append(categoryButton(node, "このカテゴリすべて"));
          branch.append(renderList(node.children.values(), depth + 1));
          li.append(branch);
        } else {
          li.append(categoryButton(node, node.label));
        }
        list.append(li);
      }
      return list;
    }

    const roots = ["daily", "fast"].map(name => tree.get(name)).filter(Boolean);
    const rest = new Map([...tree].filter(([name]) => name !== "daily" && name !== "fast"));
    if (rest.size) roots.push({label: "その他", path: "", children: rest});
    root.append(renderList(roots, 0));
    const other = root.querySelector(":scope > ul > li:last-child > details");
    if (rest.size && other) other.open = false;
  }

  function setupDashboard() {
    const searchInput = document.getElementById("library-search");
    const cards = Array.from(document.querySelectorAll("[data-library-card]"));
    if (!searchInput || cards.length === 0) return;

    buildCategoryTree(document.getElementById("category-tree"), cards);
    const filterButtons = Array.from(
      document.querySelectorAll("[data-filter-group][data-filter-value]")
    );
    const resetButtons = Array.from(
      document.querySelectorAll("#filter-reset, [data-reset-filters]")
    );
    const sections = Array.from(document.querySelectorAll("[data-result-section]"));
    const modes = Array.from(document.querySelectorAll('[name="search-mode"]'));
    const resultCount = document.getElementById("result-count");
    const resultLabel = document.getElementById("result-label");
    const emptyState = document.getElementById("dashboard-empty");
    const indexStatus = document.getElementById("search-index-status");
    const indexRetry = document.getElementById("search-index-retry");

    const state = {kind: "all", status: "all", category: "all", mode: "title"};
    const records = cards.map(card => {
      const path = card.dataset.path;
      return {card, path, title: normalize(card.dataset.title + " " + path.split("/").pop()),
        fullPath: normalize(path)};
    });
    let indexState = "idle";
    let searchIndex = new Map();

    function syncFilterButtons() {
      filterButtons.forEach(button => {
        button.setAttribute("aria-pressed", String(
          state[button.dataset.filterGroup] === button.dataset.filterValue
        ));
      });
    }

    function applyFilters() {
      const query = normalize(searchInput.value);
      const terms = query ? query.split(" ") : [];
      const needsIndex = state.mode === "full" && terms.length > 0;
      if (needsIndex && indexState === "idle") loadIndex();
      const waiting = needsIndex && indexState === "loading";
      const failed = needsIndex && indexState === "error";
      if (indexStatus && indexRetry) {
        indexStatus.parentElement.hidden = !(waiting || failed);
        indexStatus.textContent = waiting ? "全文検索を準備中…" : failed
          ? "全文検索を読み込めませんでした。タイトルの一致のみ表示しています。" : "";
        indexRetry.hidden = !failed;
      }

      let visibleTotal = 0;
      for (const {card, path, title, fullPath} of records) {
        const searchable = needsIndex && indexState === "ready"
          ? title + " " + fullPath + " " + (searchIndex.get(path) ?? "") : title;
        const {kind, status, category} = card.dataset;
        const visible = terms.every(term => searchable.includes(term))
          && (state.kind === "all" || state.kind === kind)
          && (state.status === "all" || state.status === status)
          && (state.category === "all" || state.category === category
              || category.startsWith(state.category + "/"));
        card.hidden = !visible;
        if (visible) visibleTotal++;
      }

      sections.forEach(section => {
        const kind = section.dataset.resultSection;
        const visibleCards = section.querySelectorAll("[data-library-card]:not([hidden])");
        const countTarget = section.querySelector(`[data-visible-count="${kind}"]`);
        section.hidden = visibleCards.length === 0;
        if (countTarget) countTarget.textContent = String(visibleCards.length);
      });
      if (resultCount) resultCount.textContent = String(visibleTotal);
      if (resultLabel) resultLabel.textContent = visibleTotal === 1 ? "item" : "items";
      if (emptyState) emptyState.hidden = waiting || visibleTotal !== 0;
    }

    async function loadIndex() {
      indexState = "loading";
      try {
        const response = await fetch(searchInput.dataset.indexUrl);
        if (!response.ok) throw new Error("Search index unavailable");
        const data = await response.json();
        if (!data || Array.isArray(data) || typeof data !== "object") {
          throw new Error("Invalid search index");
        }
        searchIndex = new Map(Object.entries(data).map(([path, entry]) =>
          [path, normalize(entry.body + " " + entry.code)]
        ));
        if (!searchIndex.size) throw new Error("Empty search index");
        indexState = "ready";
      } catch (_) {
        indexState = "error";
      }
      applyFilters();
    }

    function resetFilters() {
      state.kind = "all";
      state.status = "all";
      state.category = "all";
      searchInput.value = "";
      syncFilterButtons();
      applyFilters();
    }

    filterButtons.forEach(button => {
      button.addEventListener("click", () => {
        const {filterGroup: group, filterValue: value} = button.dataset;
        state[group] = value;
        if (group === "category" && value !== "all") state.kind = "library";
        if (group === "kind" && value === "verification") state.category = "all";
        syncFilterButtons();
        applyFilters();
      });
    });
    resetButtons.forEach(button => button.addEventListener("click", resetFilters));
    modes.forEach(mode => mode.addEventListener("change", () => {
      state.mode = mode.value;
      searchInput.placeholder = mode.value === "full"
        ? "説明、ソースコード、ファイル名などで検索…" : "タイトルやファイル名で検索…";
      applyFilters();
    }));
    if (indexRetry) indexRetry.addEventListener("click", () => {
      if (indexState !== "error") return;
      indexState = "idle";
      applyFilters();
    });
    searchInput.addEventListener("input", applyFilters);
    document.addEventListener("keydown", event => {
      const active = document.activeElement;
      const typing = active && (active.matches("input,textarea,select") || active.isContentEditable);
      if (event.key === "/" && !typing && !event.ctrlKey && !event.metaKey && !event.altKey) {
        event.preventDefault();
        searchInput.focus();
        searchInput.select();
      }
      if (event.key === "Escape" && (active === searchInput || searchInput.value)) {
        searchInput.value = "";
        searchInput.blur();
        applyFilters();
      }
    });
    syncFilterButtons();
    applyFilters();
  }

  function initialize() {
    setupVerifyStatus();
    setupDashboard();
  }

  if (document.readyState === "loading") {
    document.addEventListener("DOMContentLoaded", initialize);
  } else {
    initialize();
  }
})();
