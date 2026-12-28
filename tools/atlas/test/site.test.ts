import { expect, test } from "bun:test";
import type { Graph } from "../src/contract";
import { loadAtlas } from "../src/load";
import type { Machine } from "../src/schema";
import { Sim, nextEvent } from "../src/sim";
import { slug } from "../src/site/ui";
import { shortest } from "../src/site/views/graph";
import { readingOrder } from "../src/svg";
import { door } from "./fixture";

const names = ["a", "b", "c", "d", "alone"];
const links: Graph["links"] = [
  { from: 0, to: 1, kind: "parent" },
  { from: 1, to: 2, kind: "calls" },
  { from: 2, to: 3, kind: "calls" },
  { from: 3, to: 0, kind: "state" },
];
const g: Graph = { note: "", nodes: names.map((id) => ({ id: `m:${id}`, label: id, slice: "ui", kind: "fsm" })), links };
const near = new Map(names.map((_, i) => [i, links.flatMap((l, k) => (l.from === i || l.to === i ? [k] : []))]));
const all = (): boolean => true;

test("a path takes the fewest connections, in the order they are walked", () => {
  expect(shortest(g, near, 0, 3, all, false)).toEqual([3]);
  expect(shortest(g, near, 0, 2, all, false)).toHaveLength(2);
  expect(shortest(g, near, 1, 1, all, false)).toEqual([]);
});

test("a path can follow the arrows only, and leaves out hidden connections", () => {
  expect(shortest(g, near, 0, 3, all, true)).toEqual([0, 1, 2]);
  expect(shortest(g, near, 0, 3, (li) => links[li].kind !== "state", false)).toEqual([0, 1, 2]);
  expect(shortest(g, near, 0, 4, all, false)).toEqual([]);
  expect(shortest(g, near, 0, 3, (li) => links[li].kind === "parent", false)).toEqual([]);
});

test("the simulator names the transitions that their condition holds back", () => {
  const sim = new Sim(door);
  expect(sim.blocked()).toEqual([0]);
  sim.env.key = 1;
  expect(sim.blocked()).toEqual([]);
  sim.env.key = 0;
  sim.fire("push");
  expect(sim.blocked()).toEqual([]);
});

test("states are ordered from the initial one along the transitions", () => {
  expect(readingOrder(door)[0]).toBe("closed");
  const back: Machine = { ...structuredClone(door), initial: "locked" };
  expect(readingOrder(back)[0]).toBe("locked");
  expect([...readingOrder(back)].sort()).toEqual(door.states.map((s) => s.id).sort());
});

test("every curiosity has its own address", () => {
  const seen = loadAtlas().curiosities.map((c) => slug(c.title));
  expect(seen.filter((x, i) => !x || seen.indexOf(x) !== i)).toEqual([]);
});

test("an automatic run of the whole printer gets to printing and never cuts the power", () => {
  const m = loadAtlas().machines.find((x) => x.id === "ad5m") as Machine;
  for (const luck of [0, 0.5, 0.99]) {
    const sim = new Sim(m);
    const taken: number[] = [];
    const seen = new Set([sim.state]);
    for (let i = 0; i < 60; i++) {
      const event = sim.enabled(undefined) >= 0 ? undefined : nextEvent(sim, taken, () => luck);
      if (event) expect(m.transitions[sim.enabled(event)].from).not.toBe("*");
      const { steps } = sim.fire(event);
      if (!steps.length) break;
      taken.push(...steps.map((s) => s.index));
      seen.add(sim.state);
    }
    expect(seen.has("printing")).toBe(true);
  }
});
