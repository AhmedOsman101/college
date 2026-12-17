package smartpaint.io;

import java.io.BufferedReader;
import java.io.IOException;
import java.io.PrintWriter;
import java.nio.file.Files;
import java.nio.file.Path;
import java.util.ArrayList;
import java.util.List;
import javafx.scene.paint.Color;
import smartpaint.exceptions.DrawingFileException;
import smartpaint.exceptions.InvalidShapeException;
import smartpaint.model.Drawing;
import smartpaint.model.Shape;
import smartpaint.model.ShapeType;

/**
 * Saves and opens drawings. One line per shape, for example:
 * CIRCLE;120;80;40;#FF0000;#000000;2
 * (type; x; y; size values...; fill; outline; outline width)
 */
public final class DrawingFileManager {

    /** Result of Open: the shapes that were read and the problems found. */
    public record LoadResult(List<Shape> shapes, List<DrawingFileException> problems) { }

    private DrawingFileManager() { }

    /** Saves with try-with-resources: the writer is closed even if something fails. */
    public static void save(Drawing drawing, Path file) throws DrawingFileException {
        try (PrintWriter out = new PrintWriter(Files.newBufferedWriter(file))) {
            for (Shape s : drawing.getShapes()) {
                out.println(s.toFileLine());
            }
            if (out.checkError()) { // PrintWriter hides IO errors, so ask for them
                throw new IOException("The disk reported a write error.");
            }
        } catch (IOException | RuntimeException e) {
            throw new DrawingFileException(
                    "Could not save the drawing to '" + file.getFileName() + "'.", e);
        }
    }

    /**
     * Opens a file. A damaged LINE does not stop the program: it is skipped and
     * reported (with its line number) in LoadResult.problems().
     * A file that cannot be read at all throws DrawingFileException.
     */
    public static LoadResult open(Path file) throws DrawingFileException {
        List<Shape> shapes = new ArrayList<>();
        List<DrawingFileException> problems = new ArrayList<>();

        try (BufferedReader in = Files.newBufferedReader(file)) {
            String line;
            int lineNumber = 0;
            while ((line = in.readLine()) != null) {
                lineNumber++;
                if (line.isBlank()) {
                    continue;
                }
                try {
                    shapes.add(parseLine(line, lineNumber));
                } catch (DrawingFileException badLine) {
                    problems.add(badLine); // skip this line, keep reading
                }
            }
        } catch (IOException e) {
            throw new DrawingFileException(
                    "Could not read '" + file.getFileName() + "'. The file is missing or damaged.", e);
        }
        return new LoadResult(shapes, problems);
    }

    /** Turns one text line into a shape. */
    static Shape parseLine(String line, int lineNumber) throws DrawingFileException {
        String[] parts = line.trim().split(";", -1);

        ShapeType type;
        try {
            type = ShapeType.fromName(parts[0]);
        } catch (IllegalArgumentException e) {
            throw bad(lineNumber, "unknown shape type '" + parts[0] + "'", e);
        }

        try {
            Shape shape = type.create(0, 0);
            int sizeCount = shape.getParams().length;
            int expected = 3 + sizeCount + 3;
            if (parts.length != expected) {
                throw bad(lineNumber, type.name() + " needs " + expected + " values but has "
                        + parts.length, null);
            }

            double x;
            double y;
            double[] size = new double[sizeCount];
            double strokeWidth;
            try {
                x = Double.parseDouble(parts[1]);
                y = Double.parseDouble(parts[2]);
                for (int i = 0; i < sizeCount; i++) {
                    size[i] = Double.parseDouble(parts[3 + i]);
                }
                strokeWidth = Double.parseDouble(parts[3 + sizeCount + 2]);
            } catch (NumberFormatException e) {
                // exception chaining: keep the original NumberFormatException as the cause
                throw bad(lineNumber, "a number is not valid (" + e.getMessage() + ")", e);
            }

            Color fill;
            Color stroke;
            try {
                fill = Color.web(parts[3 + sizeCount].trim());
                stroke = Color.web(parts[3 + sizeCount + 1].trim());
            } catch (IllegalArgumentException e) {
                throw bad(lineNumber, "a colour is not valid", e);
            }

            Shape result = type.create(x, y);
            result.setParams(size);
            result.setFill(fill);
            result.setStroke(stroke);
            result.setStrokeWidth(strokeWidth);
            return result;
        } catch (InvalidShapeException e) {
            throw bad(lineNumber, e.getMessage(), e);
        }
    }

    private static DrawingFileException bad(int lineNumber, String problem, Throwable cause) {
        String message = "Line " + lineNumber + ": " + problem;
        return cause == null
                ? new DrawingFileException(message)
                : new DrawingFileException(message, cause);
    }
}
