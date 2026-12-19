import { useEffect, useState, type ComponentType } from "react";
import { Roadmap } from "./pages/Roadmap";
import { ComponentsPage } from "./pages/Components";
import { Diagrams } from "./pages/Diagrams";
import { Algorithm } from "./pages/Algorithm";
import { CodeVisualizer } from "./pages/CodeVisualizer";
import { PowerResearch } from "./pages/PowerResearch";
import { MazeLayout } from "./pages/MazeLayout";
import type { PageKey } from "./components/Navbar";
import "./index.css";

const PAGES: Record<PageKey, ComponentType> = {
  roadmap: Roadmap,
  components: ComponentsPage,
  diagrams: Diagrams,
  algorithm: Algorithm,
  code: CodeVisualizer,
  power: PowerResearch,
  maze: MazeLayout,
};

function pageFromHash(): PageKey {
  const key = location.hash.replace(/^#\/?/, "") as PageKey;
  return key in PAGES ? key : "roadmap";
}

export function App() {
  const [page, setPage] = useState<PageKey>(pageFromHash);

  useEffect(() => {
    const onHashChange = () => setPage(pageFromHash());
    window.addEventListener("hashchange", onHashChange);
    return () => window.removeEventListener("hashchange", onHashChange);
  }, []);

  const Page = PAGES[page];
  return <Page />;
}

export default App;
