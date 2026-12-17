package smartpaint.model;

import javafx.scene.canvas.GraphicsContext;
import javafx.scene.paint.Color;
import smartpaint.exceptions.InvalidShapeException;

/**
 * Isosceles triangle inside a bounding box. (x, y) is the top-left corner of
 * the box; the corners are: top-middle, bottom-left and bottom-right.
 */
public class TriangleShape extends Shape {

    private double width;
    private double height;

    public TriangleShape(double x, double y, double width, double height,
                         Color fill, Color stroke, double strokeWidth) throws InvalidShapeException {
        super(x, y, fill, stroke, strokeWidth);
        checkPositive(width, "width");
        checkPositive(height, "height");
        this.width = width;
        this.height = height;
    }

    public TriangleShape(double x, double y, double width, double height) throws InvalidShapeException {
        this(x, y, width, height, DEFAULT_FILL, DEFAULT_STROKE, 2);
    }

    private double[] xs() {
        return new double[] {x + width / 2, x, x + width};
    }

    private double[] ys() {
        return new double[] {y, y + height, y + height};
    }

    @Override
    public void draw(GraphicsContext gc) {
        applyStyle(gc);
        gc.fillPolygon(xs(), ys(), 3);
        gc.strokePolygon(xs(), ys(), 3);
    }

    @Override
    public boolean contains(double px, double py) {
        double[] cx = xs();
        double[] cy = ys();
        double d1 = side(px, py, cx[0], cy[0], cx[1], cy[1]);
        double d2 = side(px, py, cx[1], cy[1], cx[2], cy[2]);
        double d3 = side(px, py, cx[2], cy[2], cx[0], cy[0]);
        boolean hasNegative = d1 < 0 || d2 < 0 || d3 < 0;
        boolean hasPositive = d1 > 0 || d2 > 0 || d3 > 0;
        return !(hasNegative && hasPositive); // all on the same side => inside
    }

    private static double side(double px, double py, double ax, double ay, double bx, double by) {
        return (px - bx) * (ay - by) - (ax - bx) * (py - by);
    }

    @Override
    public void resize(double factor) throws InvalidShapeException {
        checkFactor(factor);
        double w = width * factor;
        double h = height * factor;
        checkPositive(w, "width");
        checkPositive(h, "height");
        width = w;
        height = h;
    }

    @Override
    public double area() {
        return width * height / 2;
    }

    @Override
    public ShapeType getType() {
        return ShapeType.TRIANGLE;
    }

    @Override
    public double[] getParams() {
        return new double[] {width, height};
    }

    @Override
    public void setParams(double[] params) throws InvalidShapeException {
        requireCount(params, 2);
        checkPositive(params[0], "width");
        checkPositive(params[1], "height");
        width = params[0];
        height = params[1];
    }

    @Override
    public void defineByDrag(double x0, double y0, double x1, double y1) throws InvalidShapeException {
        double w = Math.abs(x1 - x0);
        double h = Math.abs(y1 - y0);
        checkPositive(w, "width");
        checkPositive(h, "height");
        this.x = Math.min(x0, x1);
        this.y = Math.min(y0, y1);
        this.width = w;
        this.height = h;
    }
}
