import type { ReactNode } from "react";

const INLINE = /(\*\*[^*]+\*\*|\*[^*]+\*|`[^`]+`|\[[^\]]+\]\([^)]+\)|https?:\/\/[^\s)]+)/g;

function linkHref(href: string) {
  if (/^https?:\/\//.test(href) || href.startsWith("#")) return href;
  if (href.endsWith(".md") || href.endsWith(".ino")) {
    if (href.startsWith("docs/")) return "/" + href;
    if (href.startsWith("assignment-2/")) return "/" + href;
    return "/docs/" + href.replace(/^\.\//, "");
  }
  return href;
}

function inline(text: string): ReactNode[] {
  const out: ReactNode[] = [];
  let last = 0;
  let match: RegExpExecArray | null;
  INLINE.lastIndex = 0;
  while ((match = INLINE.exec(text))) {
    if (match.index > last) out.push(text.slice(last, match.index));
    const token = match[0];
    let node: ReactNode = token;
    if (token.startsWith("**")) node = <strong>{token.slice(2, -2)}</strong>;
    else if (token.startsWith("*")) node = <em>{token.slice(1, -1)}</em>;
    else if (token.startsWith("`")) node = <code>{token.slice(1, -1)}</code>;
    else if (/^https?:/.test(token))
      node = (
        <a href={token} target="_blank" rel="noreferrer">
          {token}
        </a>
      );
    else {
      const link = token.match(/^\[([^\]]+)\]\(([^)]+)\)$/);
      if (link) {
        const label = link[1] ?? "";
        const href = linkHref(link[2] ?? "");
        node = /^https?:/.test(href) ? (
          <a href={href} target="_blank" rel="noreferrer">
            {label}
          </a>
        ) : (
          <a href={href}>{label}</a>
        );
      }
    }
    out.push(<span key={match.index}>{node}</span>);
    last = match.index + token.length;
  }
  if (last < text.length) out.push(text.slice(last));
  return out;
}

function isTableRow(line: string) {
  return line.trim().startsWith("|") && line.trim().endsWith("|");
}

function cells(line: string) {
  return line
    .trim()
    .slice(1, -1)
    .split("|")
    .map((c) => c.trim());
}

function isSeparator(line: string) {
  return cells(line).every((c) => /^:?-{2,}:?$/.test(c));
}

export function Markdown({ source }: { source: string }) {
  const lines = source.split("\n");
  const at = (n: number) => lines[n] ?? "";
  const blocks: ReactNode[] = [];
  let i = 0;
  let key = 0;

  while (i < lines.length) {
    const line = at(i);
    if (!line.trim()) {
      i++;
      continue;
    }
    if (/^---\s*$/.test(line)) {
      blocks.push(<hr key={key++} />);
      i++;
      continue;
    }
    const heading = line.match(/^(#{1,6})\s+(.*)$/);
    if (heading) {
      const level = (heading[1] ?? "#").length;
      const Tag = `h${level}` as "h1" | "h2" | "h3" | "h4" | "h5" | "h6";
      blocks.push(<Tag key={key++}>{inline(heading[2] ?? "")}</Tag>);
      i++;
      continue;
    }
    if (isTableRow(line)) {
      const rows: string[][] = [];
      while (i < lines.length && isTableRow(at(i))) {
        if (!isSeparator(at(i))) rows.push(cells(at(i)));
        i++;
      }
      const [head, ...body] = rows;
      blocks.push(
        <div className="table-scroll" key={key++}>
          <table>
            <thead>
              <tr>
                {head?.map((cell, n) => (
                  <th key={n}>{inline(cell)}</th>
                ))}
              </tr>
            </thead>
            <tbody>
              {body.map((row, r) => (
                <tr key={r}>
                  {row.map((cell, c) => (
                    <td key={c}>{inline(cell)}</td>
                  ))}
                </tr>
              ))}
            </tbody>
          </table>
        </div>,
      );
      continue;
    }
    if (/^\s*[-*]\s+/.test(line)) {
      const items: string[] = [];
      while (i < lines.length && /^\s*[-*]\s+/.test(at(i))) {
        items.push(at(i).replace(/^\s*[-*]\s+/, ""));
        i++;
      }
      blocks.push(
        <ul key={key++}>
          {items.map((item, n) => (
            <li key={n}>{inline(item)}</li>
          ))}
        </ul>,
      );
      continue;
    }
    if (/^\s*\d+\.\s+/.test(line)) {
      const items: string[] = [];
      while (i < lines.length && /^\s*\d+\.\s+/.test(at(i))) {
        items.push(at(i).replace(/^\s*\d+\.\s+/, ""));
        i++;
      }
      blocks.push(
        <ol key={key++}>
          {items.map((item, n) => (
            <li key={n}>{inline(item)}</li>
          ))}
        </ol>,
      );
      continue;
    }

    const paragraph: string[] = [line.trim()];
    i++;
    while (
      i < lines.length &&
      at(i).trim() &&
      !/^#{1,6}\s+/.test(at(i)) &&
      !/^---\s*$/.test(at(i)) &&
      !isTableRow(at(i)) &&
      !/^\s*[-*]\s+/.test(at(i)) &&
      !/^\s*\d+\.\s+/.test(at(i))
    ) {
      paragraph.push(at(i).trim());
      i++;
    }
    blocks.push(<p key={key++}>{inline(paragraph.join(" "))}</p>);
  }

  return <article className="markdown">{blocks}</article>;
}

export default Markdown;
