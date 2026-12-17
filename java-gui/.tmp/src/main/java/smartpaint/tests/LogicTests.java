package smartpaint.tests;

import java.io.IOException;
import java.nio.file.Files;
import java.nio.file.Path;
import java.util.List;
import javafx.scene.paint.Color;
import smartpaint.exceptions.DrawingFileException;
import smartpaint.exceptions.InvalidShapeException;
import smartpaint.exceptions.ShapeNotSelectedException;
import smartpaint.io.DrawingFileManager;
import smartpaint.io.DrawingFileManager.LoadResult;
import smartpaint.model.CircleShape;
import smartpaint.model.Colorable;
import smartpaint.model.Drawing;
import smartpaint.model.Layer;
import smartpaint.model.Movable;
import smartpaint.model.RectangleShape;
import smartpaint.model.Resizable;
import smartpaint.model.Shape;
import smartpaint.model.ShapeType;
import smartpaint.model.TextLabel;

/**
 * Automated checks of the program logic (no window needed).
 * Run: java ... smartpaint.tests.LogicTests   -> prints PASS / FAIL for every case.
 */
public class LogicTests {

    private static int passed = 0;
    private static int failed = 0;

    public static void main(String[] args) throws Exception {
        t1DrawEveryShapeType();
        t2SelectTopMost();
        t3Move();
        t4ResizeAndRecolor();
        t5SaveOpenRoundTrip();
        t6GenericLayerAndTextLabel();
        e1ZeroSizeShape();
        e2ResizeFactorOutOfRange();
        e3NothingSelected();
        e4DamagedFile();
        e5MissingFile();
        e6SaveToBadPath();
        System.out.println();
        System.out.println("Passed: " + passed + "   Failed: " + failed);
        if (failed > 0) {
            System.exit(1);
        }
    }

    // ---------------- normal cases ----------------

    static void t1DrawEveryShapeType() throws Exception {
        boolean ok = true;
        StringBuilder info = new StringBuilder();
        for (ShapeType type : ShapeType.values()) {
            Shape s = type.create(100, 100);
            s.defineByDrag(100, 100, 160, 150);
            boolean hasArea = type == ShapeType.LINE ? s.area() == 0 : s.area() > 0;
            ok &= s.getType() == type && hasArea;
            info.append(type.getLabel()).append(" area=").append(Math.round(s.area())).append("; ");
        }
        report("T1 create + drag every ShapeType (" + ShapeType.values().length + " shapes)", ok, info.toString());
    }

    static void t2SelectTopMost() throws Exception {
        Drawing d = new Drawing();
        Shape back = new RectangleShape(0, 0, 100, 100);
        Shape front = new RectangleShape(50, 50, 100, 100);
        d.add(back);
        d.add(front);
        boolean ok = d.findShapeAt(75, 75) == front        // overlap: top-most wins
                && d.findShapeAt(10, 10) == back
                && d.findShapeAt(500, 500) == null;
        report("T2 findShapeAt returns the top-most shape", ok, "overlap -> front, empty -> null");
    }

    static void t3Move() throws Exception {
        Shape c = new CircleShape(100, 100, 20);
        Movable m = c;                       // used only through the interface
        m.moveBy(15, -10);
        report("T3 moveBy(15,-10) on (100,100)", c.getX() == 115 && c.getY() == 90, "now (" + c.getX() + "," + c.getY() + ")");
    }

    static void t4ResizeAndRecolor() throws Exception {
        CircleShape c = new CircleShape(0, 0, 10);
        double before = c.area();
        Resizable r = c;
        r.resize(2);
        Colorable col = c;
        col.setFill(Color.RED);
        boolean ok = c.getRadius() == 20 && Math.abs(c.area() / before - 4) < 1e-9 && c.getFillColor().equals(Color.RED);
        report("T4 resize x2 and recolor", ok, "radius 10 -> " + c.getRadius() + ", area x4");
    }

    static void t5SaveOpenRoundTrip() throws Exception {
        Drawing d = new Drawing();
        for (ShapeType type : ShapeType.values()) {
            Shape s = type.create(30, 40);
            s.setFill(Color.web("#FF8800"));
            d.add(s);
        }
        Path file = Files.createTempFile("sp-roundtrip", ".txt");
        DrawingFileManager.save(d, file);
        LoadResult back = DrawingFileManager.open(file);
        boolean ok = back.problems().isEmpty() && back.shapes().size() == d.size();
        for (int i = 0; ok && i < d.size(); i++) {
            ok = d.getShapes().get(i).toFileLine().equals(back.shapes().get(i).toFileLine());
        }
        Files.deleteIfExists(file);
        report("T5 save then open gives identical shapes", ok, back.shapes().size() + " shapes, first line: " + d.getShapes().get(0).toFileLine());
    }

    static void t6GenericLayerAndTextLabel() throws Exception {
        Drawing d = new Drawing();
        d.add(new CircleShape(0, 0, 10));
        d.add(new RectangleShape(0, 0, 5, 5));
        d.add(new CircleShape(50, 50, 20));
        Layer<CircleShape> circles = d.layerOf(CircleShape.class, "circles");
        TextLabel label = new TextLabel("Hello", 5, 5);
        label.moveBy(10, 10);
        boolean ok = circles.size() == 2 && circles.get(0).getRadius() == 10 && label.getX() == 15;
        report("T6 Layer<CircleShape> holds only circles; TextLabel is Movable", ok, "layer size " + circles.size());
    }

    // ---------------- error cases ----------------

    static void e1ZeroSizeShape() {
        boolean ok = true;
        String msg = "";
        try {
            ShapeType.CIRCLE.create(10, 10).defineByDrag(10, 10, 10, 10);
            ok = false;
        } catch (InvalidShapeException e) {
            msg = e.getMessage();
        }
        try {
            new CircleShape(0, 0, -5);
            ok = false;
        } catch (InvalidShapeException e) {
            ok &= e.getMessage().contains("greater than zero");
        }
        report("E1 zero / negative size -> InvalidShapeException", ok, msg);
    }

    static void e2ResizeFactorOutOfRange() throws Exception {
        CircleShape c = new CircleShape(0, 0, 10);
        double[] bad = {0.05, 11, 0, -2, Double.NaN};
        int caught = 0;
        for (double f : bad) {
            try {
                c.resize(f);
            } catch (InvalidShapeException e) {
                caught++;
            }
        }
        c.resize(0.1);
        c.resize(10); // the limits themselves are allowed
        report("E2 factor 0.05, 11, 0, -2, NaN rejected; 0.1 and 10 accepted", caught == bad.length && Math.abs(c.getRadius() - 10) < 1e-9,
                caught + " of " + bad.length + " rejected, radius unchanged by bad values");
    }

    static void e3NothingSelected() throws Exception {
        Drawing d = new Drawing();
        d.add(new CircleShape(0, 0, 10));
        int caught = 0;
        try {
            d.getSelected();
        } catch (ShapeNotSelectedException e) {
            caught++;
        }
        try {
            d.removeSelected();
        } catch (ShapeNotSelectedException e) {
            caught++;
        }
        report("E3 getSelected / removeSelected with no selection -> ShapeNotSelectedException", caught == 2 && d.size() == 1, "shape count still " + d.size());
    }

    static void e4DamagedFile() throws Exception {
        Path file = Files.createTempFile("sp-damaged", ".txt");
        Files.write(file, List.of(
                "CIRCLE;120;80;40;#FF0000;#000000;2",
                "CIRCLE;120;80;abc;#FF0000;#000000;2",
                "HEXAGON;10;10;30;#FF0000;#000000;2",
                "RECTANGLE;50;50;100;#00FF00;#000000;2",
                "TRIANGLE;10;10;60;50;notacolour;#000000;2",
                "CIRCLE;30;30;-5;#FF0000;#000000;2",
                "LINE;10;10;90;40;#0000FF;#000000;3"));
        LoadResult r = DrawingFileManager.open(file);
        Files.deleteIfExists(file);
        List<DrawingFileException> p = r.problems();
        boolean ok = r.shapes().size() == 2 && p.size() == 5
                && p.get(0).getMessage().startsWith("Line 2:")
                && p.get(0).getCause() instanceof NumberFormatException
                && p.get(4).getMessage().startsWith("Line 6:");
        report("E4 damaged file: 2 good lines loaded, 5 bad lines reported with line numbers + cause", ok,
                p.size() + " problems; first: " + (p.isEmpty() ? "-" : p.get(0).getMessage() + " | cause=" + p.get(0).getCause()));
    }

    static void e5MissingFile() {
        boolean ok = false;
        String info = "";
        try {
            DrawingFileManager.open(Path.of("no-such-folder", "missing.txt"));
        } catch (DrawingFileException e) {
            ok = e.getCause() instanceof IOException;
            info = e.getMessage() + " | cause=" + e.getCause().getClass().getSimpleName();
        }
        report("E5 open missing file -> DrawingFileException chaining an IOException", ok, info);
    }

    static void e6SaveToBadPath() throws Exception {
        boolean ok = false;
        String info = "";
        Drawing d = new Drawing();
        d.add(new CircleShape(0, 0, 10));
        try {
            DrawingFileManager.save(d, Path.of("no-such-folder", "out.txt"));
        } catch (DrawingFileException e) {
            ok = e.getCause() instanceof IOException;
            info = e.getMessage();
        }
        report("E6 save to an impossible path -> DrawingFileException, program keeps running", ok, info);
    }

    private static void report(String name, boolean ok, String detail) {
        if (ok) {
            passed++;
        } else {
            failed++;
        }
        System.out.println((ok ? "PASS  " : "FAIL  ") + name);
        System.out.println("        actual: " + detail);
    }
}
