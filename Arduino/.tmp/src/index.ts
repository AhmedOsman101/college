import { serve } from "bun";
import path from "node:path";
import index from "./index.html";

const repoRoot = path.resolve(import.meta.dir, "../..");

// The JSX pages link to the real docs and sketch in the parent repo.
// Serve those two folders instead of leaving dead relative links.
function repoFile(pathname: string): Response | null {
  if (!pathname.startsWith("/docs/") && !pathname.startsWith("/assignment-2/")) return null;
  const target = path.resolve(repoRoot, "." + pathname);
  if (!target.startsWith(repoRoot + path.sep)) return null;
  const file = Bun.file(target);
  return file.size > 0 ? new Response(file) : null;
}

const serveRepo = (req: Request) =>
  repoFile(new URL(req.url).pathname) ?? new Response("Not found", { status: 404 });

const server = serve({
  routes: {
    "/docs/*": serveRepo,
    "/assignment-2/*": serveRepo,
    "/*": index,

    "/api/hello": {
      GET() {
        return Response.json({ message: "Hello, world!", method: "GET" });
      },
      PUT() {
        return Response.json({ message: "Hello, world!", method: "PUT" });
      },
    },

    "/api/hello/:name": (req) =>
      Response.json({ message: `Hello, ${req.params.name}!` }),
  },

  development: process.env.NODE_ENV !== "production" && {
    hmr: true,
    console: true,
  },
});

console.log(`🚀 Server running at ${server.url}`);
