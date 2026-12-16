"use strict";
// ============================================================================
// pages.js: the list of pages in the code tour, in reading order.
// Offline, pages link to each other as files in this folder. Online, each page
// has its own address (url). Add a line here when a new page is written.
// ============================================================================
const TOUR_PAGES = [
  { id: "index", file: "index.html", url: "https://claude.ai/artifact/YYhRawSRLB8g3BAUHPdHpP", title: "All pages" },
  { id: "machines", file: "machines.html", url: "https://claude.ai/artifact/WFgMC55bFra1e8sHfFZJ28", title: "The robot is four machines",
    about: "The four machines on the robot, what each one can do, and where they meet." },
  { id: "catapult", file: "catapult.html", url: "https://claude.ai/artifact/12tbEhVgiioSJCDSBsvZ6S", title: "The catapult",
    about: "How the code knows when to stop pulling the catapult back." },
  { id: "arm", file: "arm.html", url: "https://claude.ai/artifact/V9JxTZwgzoXed7rvjLBHCt", title: "The arm",
    about: "Lifting to Level 4, slowing down near the top, and staying out of the catapult's way." },
  { id: "bar-shot", file: "bar-shot.html", url: "https://claude.ai/artifact/APGqhnNSi29mzxEF7cr4as", title: "The bar shot",
    about: "One button, four steps, and what the code does when a step goes wrong." }
];
const TOUR_ONLINE = location.protocol !== "file:";      // opened from the web, not from a file on this laptop
// The address of a page: its own web address online, the file next door offline.
function tourLink(id) {
  const page = TOUR_PAGES.find(p => p.id === id);
  if (!page) return "#";
  return TOUR_ONLINE ? (page.url || "#") : page.file;
}
