#!/usr/bin/env python3
"""One-shot migration helper: HTML page -> scoped React/JSX component.

Usage: python3 tools/html2jsx.py src/foo.html PageName src/pages/PageName.tsx

It emits a component whose body is the original <body> markup, with:
  - class -> className, for -> htmlFor, SVG/HTML attribute casing fixed
  - inline style strings converted to JSX style objects
  - the page's <style> block scoped under a wrapper class
  - <script> blocks dropped (interactive pages are ported by hand)
"""
import json
import re
import sys
from html.parser import HTMLParser

VOID = {
    "area", "base", "br", "col", "embed", "hr", "img", "input", "link",
    "meta", "param", "source", "track", "wbr",
}

BLOCK = {
    "div", "section", "header", "footer", "nav", "main", "article", "aside",
    "p", "h1", "h2", "h3", "h4", "h5", "h6", "ul", "ol", "li", "dl", "dt", "dd",
    "table", "thead", "tbody", "tfoot", "tr", "td", "th", "caption",
    "svg", "g", "defs", "marker", "lineargradient", "radialgradient", "pattern",
    "button", "form", "fieldset", "label", "pre", "blockquote", "figure",
}

ATTR = {
    "class": "className",
    "for": "htmlFor",
    "tabindex": "tabIndex",
    "maxlength": "maxLength",
    "minlength": "minLength",
    "autocomplete": "autoComplete",
    "enctype": "encType",
    "colspan": "colSpan",
    "rowspan": "rowSpan",
    "cellpadding": "cellPadding",
    "cellspacing": "cellSpacing",
    "readonly": "readOnly",
    "viewbox": "viewBox",
    "preserveaspectratio": "preserveAspectRatio",
    "gradientunits": "gradientUnits",
    "gradienttransform": "gradientTransform",
    "patternunits": "patternUnits",
    "patterncontentunits": "patternContentUnits",
    "markerwidth": "markerWidth",
    "markerheight": "markerHeight",
    "refx": "refX",
    "refy": "refY",
    "markerunits": "markerUnits",
    "clippathunits": "clipPathUnits",
    "attributename": "attributeName",
    "attributetype": "attributeType",
    "calcmode": "calcMode",
    "keytimes": "keyTimes",
    "values": "values",
    "xlink:href": "xlinkHref",
    "xmlns:xlink": "xmlnsXlink",
}

BOOL_ATTRS = {
    "allowfullscreen", "async", "autofocus", "autoplay", "checked", "controls",
    "default", "defer", "disabled", "formnovalidate", "hidden", "ismap",
    "itemscope", "loop", "multiple", "muted", "nomodule", "novalidate", "open",
    "playsinline", "required", "reversed", "selected", "truespeed",
}

SVG_CAMEL = {
    "font-family", "font-size", "font-weight", "font-style", "letter-spacing",
    "text-anchor", "dominant-baseline", "baseline-shift", "text-decoration",
    "stroke-width", "stroke-linecap", "stroke-linejoin", "stroke-dasharray",
    "stroke-dashoffset", "stroke-miterlimit", "stroke-opacity", "fill-rule",
    "fill-opacity", "clip-rule", "stop-color", "stop-opacity", "marker-end",
    "marker-start", "marker-mid", "vector-effect", "shape-rendering",
    "color-interpolation", "pointer-events",
}


def camel(name: str) -> str:
    if "-" not in name:
        return name
    if name.startswith(("data-", "aria-")):
        return name
    head, *rest = name.split("-")
    return head + "".join(p[:1].upper() + p[1:] for p in rest)


def attr_name(name: str) -> str:
    low = name.lower()
    if low in ATTR:
        return ATTR[low]
    if low in SVG_CAMEL or low in BOOL_ATTRS:
        return camel(low)
    return camel(low)


def style_jsx(value: str) -> str:
    pairs = []
    for decl in value.split(";"):
        if not decl.strip() or ":" not in decl:
            continue
        key, val = decl.split(":", 1)
        pairs.append(f"{camel(key.strip())}: {json.dumps(val.strip())}")
    return "style={{ " + ", ".join(pairs) + " }}"


def escape_text(text: str) -> str:
    return (
        text.replace("&", "&amp;")
        .replace("<", "&lt;")
        .replace(">", "&gt;")
        .replace("{", '{"{"}')
        .replace("}", '{"}"}')
    )


def attrs_jsx(attrs):
    out = []
    for raw_name, raw_value in attrs:
        name = attr_name(raw_name)
        if raw_name.lower() in BOOL_ATTRS:
            out.append(name)
            continue
        if name == "style" and raw_value is not None:
            out.append(style_jsx(raw_value))
            continue
        if raw_value is None:
            out.append(name)
        else:
            out.append(f"{name}={json.dumps(raw_value)}")
    return (" " + " ".join(out)) if out else ""


def scope_css(css: str, scope: str) -> str:
    out, i = [], 0
    while i < len(css):
        start = i
        while i < len(css) and css[i] not in "{;}":
            i += 1
        head = css[start:i].strip()
        if i >= len(css):
            out.append(css[start:])
            break
        if css[i] == ";":
            out.append(head + ";")
            i += 1
            continue
        depth, j = 1, i + 1
        while j < len(css) and depth:
            if css[j] == "{":
                depth += 1
            elif css[j] == "}":
                depth -= 1
            j += 1
        body = css[i + 1 : j - 1]
        if head.startswith("@"):
            if head.startswith(("@media", "@supports", "@layer", "@container")):
                out.append(head + "{" + scope_css(body, scope) + "}")
            else:
                out.append(head + "{" + body + "}")
        else:
            selectors = []
            for sel in head.split(","):
                sel = sel.strip()
                if sel == "*":
                    selectors.append("*")
                elif sel in (":root", "html", "body"):
                    selectors.append(scope)
                else:
                    selectors.append(f"{scope} {sel}")
            out.append(", ".join(selectors) + "{" + body + "}")
        i = j
    return "\n".join(out)


class Converter(HTMLParser):
    def __init__(self):
        super().__init__(convert_charrefs=False)
        self.out = []
        self.styles = []
        self.in_body = False
        self.capture = None
        self.buffer = []
        self.depth = 0

    def _indent(self):
        return "  " * self.depth

    def _emit(self, text):
        self.out.append(text)

    def handle_starttag(self, tag, attrs):
        if tag in ("style", "script"):
            self.capture = tag
            self.buffer = []
            return
        if tag == "body":
            self.in_body = True
            return
        if not self.in_body:
            return
        block = tag in BLOCK and tag not in VOID
        if block:
            self._emit("\n" + self._indent())
        self._emit(f"<{tag}{attrs_jsx(attrs)}" + (" />" if tag in VOID else ">"))
        if block:
            self.depth += 1

    def handle_startendtag(self, tag, attrs):
        if not self.in_body:
            return
        self._emit(f"<{tag}{attrs_jsx(attrs)} />")

    def handle_endtag(self, tag):
        if tag in ("style", "script"):
            if self.capture == tag:
                self.styles.append("\n".join(self.buffer)) if tag == "style" else None
                self.capture, self.buffer = None, []
            return
        if tag == "body":
            self.in_body = False
            return
        if tag == "html":
            return
        if not self.in_body or tag in VOID:
            return
        if tag in BLOCK:
            self.depth = max(0, self.depth - 1)
            self._emit("\n" + self._indent())
        self._emit(f"</{tag}>")

    def handle_data(self, data):
        if self.capture:
            self.buffer.append(data)
        elif self.in_body:
            self._emit(escape_text(data))

    def handle_entityref(self, name):
        if self.capture:
            self.buffer.append("&" + name + ";")
        elif self.in_body:
            self._emit("&" + name + ";")

    def handle_charref(self, name):
        if self.capture:
            self.buffer.append("&#" + name + ";")
        elif self.in_body:
            self._emit("&#" + name + ";")

    def handle_comment(self, data):
        if self.in_body:
            self._emit("{/* " + data.strip() + " */}")


def main():
    src, component, dest = sys.argv[1], sys.argv[2], sys.argv[3]
    html = open(src, encoding="utf-8").read()
    conv = Converter()
    conv.feed(html)
    css = scope_css("\n".join(conv.styles), "." + component.lower())
    body = "".join(conv.out).strip()
    tsx = f'''// Generated by tools/html2jsx.py from {src.split("/")[-1]}.
// Keep the markup in JSX; shared nav/footer live in src/components.
import "../styles/{component.lower()}.css";

export function {component}() {{
  return (
    <div className="{component.lower()}">
{body}
    </div>
  );
}}

export default {component};
'''
    open(dest, "w", encoding="utf-8").write(tsx)
    css_path = "src/styles/" + component.lower() + ".css"
    open(css_path, "w", encoding="utf-8").write(css + "\n")
    print(f"wrote {dest} ({len(tsx)} bytes) and {css_path} ({len(css)} bytes)")


if __name__ == "__main__":
    main()
