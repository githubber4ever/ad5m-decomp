import type { Component } from "../../contract";
import { type Firmware, GROUP_COLOR, STATUS_DOC, bareName, isMatched, loadFirmware, loadStack } from "../data";
import { breakable, bytes, h, hex, icon, num, percent } from "../dom";
import { proofText, shareOf, sizeText } from "../strata";
import { type View, bar, chips, lead, levels, swatch } from "../ui";

type Row = { label: string; href: string; remainingHref?: string; color: string; count: number; exact: number; matched: number; bytes: number; exactBytes: number; matchedBytes: number };

function tally(fw: Firmware, key: (i: number) => number, row: (k: number) => Pick<Row, "label" | "href" | "remainingHref" | "color">): Row[] {
  const out = new Map<number, Row>();
  for (let i = 0; i < fw.count; i++) {
    const k = key(i);
    let r = out.get(k);
    if (!r) {
      r = { ...row(k), count: 0, exact: 0, matched: 0, bytes: 0, exactBytes: 0, matchedBytes: 0 };
      out.set(k, r);
    }
    r.count++;
    r.bytes += fw.size[i];
    if (fw.status[i] === 0) {
      r.exact++;
      r.exactBytes += fw.size[i];
    }
    if (isMatched(fw.status[i])) {
      r.matched++;
      r.matchedBytes += fw.size[i];
    }
  }
  return [...out.values()];
}

export async function coverage(): Promise<View> {
  const [fw, stack] = await Promise.all([loadFirmware(), loadStack()]);
  const t = fw.total;
  const modules = tally(fw, (i) => fw.module[i], (k) => {
    const { id, label, group } = fw.modules[k];
    return { label, href: `#/block/${id}`, remainingHref: `#/functions?status=unmatched&block=${encodeURIComponent(id)}`, color: GROUP_COLOR[group] };
  });
  const unitModule = new Map<number, number>();
  for (let i = 0; i < fw.count; i++) if (fw.unit[i] >= 0 && !unitModule.has(fw.unit[i])) unitModule.set(fw.unit[i], fw.module[i]);
  const units = tally(fw, (i) => fw.unit[i], (k) => {
    const m = fw.modules[unitModule.get(k) ?? 0];
    return { label: k < 0 ? "No unit recorded" : fw.units[k], href: `#/block/${m.id}`, color: k < 0 ? "#a9808f" : GROUP_COLOR[m.group] };
  }).filter((r) => r.matchedBytes < r.bytes);
  const left = (r: Row): number => r.bytes - r.matchedBytes;
  let metric: "bytes" | "functions" = "bytes";
  let order: "left" | "size" | "share" = "left";
  const box = h("ol", { class: "cover" });
  const fill = (): void => {
    const byBytes = metric === "bytes";
    const rows = modules.map((r) => ({
      ...r,
      total: byBytes ? r.bytes : r.count,
      done: byBytes ? r.matchedBytes : r.matched,
      identical: byBytes ? r.exactBytes : r.exact,
    }));
    const longest = Math.max(...rows.map((r) => r.total));
    rows.sort(order === "left" ? (a, b) => (b.total - b.done) - (a.total - a.done) : order === "share" ? (a, b) => a.done / a.total - b.done / b.total : (a, b) => b.total - a.total);
    box.replaceChildren(...rows.map((r) => {
      const remaining = r.count - r.matched;
      const summary = remaining ? `${num(remaining)} ${remaining === 1 ? "function" : "functions"} · ${bytes(left(r))} left` : "Complete";
      return h("li", {}, h("div", { class: "coverage-row" },
        h("a", { class: "coverage-link name", href: r.href }, swatch(r.color), r.label),
        h("span", { class: "len", style: `--w:${Math.max(0.5, (r.total / longest) * 100).toFixed(2)}%` }, levels(r.identical, r.done - r.identical, r.total, r.color)),
        h("b", {}, percent(r.done, r.total, 1)),
        h("small", {}, remaining ? h("a", { class: "coverage-link", href: r.remainingHref, "aria-label": `${r.label}, ${summary}` }, summary, icon("right")) : summary),
      ));
    }));
  };
  fill();
  const open = [...fw.va.keys()].filter((i) => !isMatched(fw.status[i]));
  const small = open.sort((a, b) => fw.size[a] - fw.size[b]).slice(0, 12);

  const sums = [0, 1, 2, 3].map((s) => {
    const list = [...fw.va.keys()].filter((i) => fw.status[i] === s);
    return { count: list.length, bytes: list.reduce((a, i) => a + fw.size[i], 0) };
  });
  const rest = { count: sums[2].count + sums[3].count, bytes: sums[2].bytes + sums[3].bytes };
  const parts = [
    { status: 0, name: "exact", href: "exact", ...sums[0] },
    { status: 1, name: "relocated", href: "reloc", ...sums[1] },
    { status: 3, name: "not matched", href: "unmatched", ...rest },
  ];
  const three = h(
    "div",
    { class: "verdicts" },
    h(
      "ul",
      {},
      ...parts.map((p) =>
        h(
          "li",
          {},
          h("a", { href: `#/functions?status=${p.href}` }, h("span", {}, h("i", { class: `fill f${p.status}`, "aria-hidden": "true" }), p.name, icon("right")), h("small", {}, `${num(p.count)} functions · ${num(p.bytes)} B`)),
          h("p", {}, STATUS_DOC[p.status]),
        ),
      ),
    ),
  );
  const measure = (label: string, exact: number, matched: number, total: number): HTMLElement =>
    h("div", { class: "coverage-measure" },
      h("span", { class: "coverage-label" }, label),
      h("strong", {}, percent(matched, total, 2)),
      levels(exact, matched - exact, total, "var(--green)"),
      h("span", { class: "coverage-count" }, `${num(matched)} / ${num(total)} matched`),
    );
  const overview = h("section", { class: "coverage-overview", "aria-label": "Reconstruction progress" },
    h("div", { class: "coverage-measures" },
      measure("Functions", t.exact, t.matched, t.functions),
      measure("Code bytes", t.exactBytes, t.matchedBytes, t.functionBytes),
      h("a", { class: "coverage-open", href: "#/functions?status=unmatched" },
        h("span", { class: "coverage-label" }, "Functions remaining"),
        h("strong", {}, num(rest.count)),
        h("span", { class: "coverage-count" }, `${num(rest.bytes)} B left`),
        icon("right"),
      ),
    ),
    three,
  );

  return {
    title: "Coverage",
    node: h(
      "div",
      { class: "page" },
      lead("Coverage", "Match status for firmwareExe. Code byte totals exclude padding between functions."),
      overview,
      h("div", { class: "toolbar coverage-toolbar" },
        h("h2", {}, "Firmware blocks"),
        chips<"bytes" | "functions">("Measure", [{ id: "bytes", text: "Bytes" }, { id: "functions", text: "Functions" }], metric, (value) => { metric = value; fill(); }),
        chips<"left" | "size" | "share">("Order", [{ id: "left", text: "Most left" }, { id: "size", text: "Largest" }, { id: "share", text: "Lowest %" }], order, (value) => { order = value; fill(); }),
      ),
      box,
      h(
        "div",
        { class: "two" },
        h(
          "section",
          {},
          h("h2", {}, "Original files with the most unmatched code"),
          h("table", { class: "rows", "aria-label": "Original files with the most unmatched code" }, h("thead", {}, h("tr", {}, h("th", { scope: "col" }, "File"), h("th", { scope: "col", class: "numeric" }, "Not matched"), h("th", { scope: "col", class: "numeric" }, "Bytes left"))), h("tbody", {}, ...units.sort((a, b) => left(b) - left(a)).slice(0, 14).map((r) => h("tr", {}, h("td", {}, swatch(r.color), " ", h("code", {}, breakable(r.label))), h("td", { class: "numeric" }, num(r.count - r.matched)), h("td", { class: "numeric" }, num(left(r))))))),
        ),
        h(
          "section",
          {},
          h("h2", {}, "Smallest unmatched functions"),
          h("table", { class: "rows", "aria-label": "Smallest unmatched functions" }, h("thead", {}, h("tr", {}, h("th", { scope: "col" }, "Function"), h("th", { scope: "col", class: "numeric" }, "Bytes"))), h("tbody", {}, ...small.map((i) => h("tr", {}, h("td", {}, h("a", { href: `#/fn/${hex(fw.va[i])}` }, h("code", {}, breakable(bareName(fw.name[i]))))), h("td", { class: "numeric" }, num(fw.size[i])))))),
          h("p", { class: "after" }, h("a", { class: "go", href: "#/functions?status=unmatched&sort=size&order=down" }, `See all ${num(open.length)} unmatched functions`, icon("right"))),
        ),
      ),
      h("h2", { class: "block-title" }, "All parts of the firmware"),
      h(
        "div",
        { class: "scroll-x", tabindex: 0, role: "region", "aria-label": "Components" },
        h(
          "table",
          { class: "rows", "aria-label": "Components" },
          h("thead", {}, h("tr", {}, ...["Component", "Size", "Matched", "Result"].map((x) => h("th", { scope: "col" }, x)))),
          h("tbody", {}, ...stack.map((c: Component) => h("tr", {}, h("td", {}, h("a", { href: `#/stack/${c.id}` }, c.name)), h("td", { class: "nowrap" }, sizeText(c)), h("td", { class: "barcell" }, c.proof === "source-built" ? "Not compared" : bar(shareOf(c), "#4fd6a0", proofText(c))), h("td", {}, proofText(c))))),
        ),
      ),
    ),
  };
}
