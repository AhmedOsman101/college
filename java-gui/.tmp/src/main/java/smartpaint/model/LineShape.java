package smartpaint.model;

import javafx.scene.canvas.GraphicsContext;
import javafx.scene.paint.Color;
import smartpaint.exceptions.InvalidShapeException;

/**
 * Line: (x, y) is the start point, (x + dx, y + dy) is the end point.
 * Because the end is stored RELATIVE to the start, the inherited moveBy()
 * moves the whole line without any change.
 */
public class LineShape extends Shape {

    private double dx;
    private double dy;

    public LineShape(double x, double y, double dx, double dy,
                     Color fill, Color stroke, double strokeWidth) throws InvalidShapeException {
        super(x, y, fill, stroke, strokeWidth);
        checkPositive(Math.hypot(dx, dy), "length");
        this.dx = dx;
        this.dy = dy;
    }

    public LineShape(double x, double y, double dx, double dy) throws InvalidShapeException {
        this(x, y, dx, dy, DEFAULT_FILL, DEFAULT_STROKE, 2);
    }

    @Override
    public void draw(GraphicsContext gc) {
        applyStyle(gc);
        gc.strokeLine(x, y, x + dx, y + dy);
    }

    /** A line is thin, so a click counts if it is close to the segment. */
    @Override
    public boolean contains(double px, double py) {
        double tolerance = Math.max(6, strokeWidth + 4);
        double lengthSquared = dx * dx + dy * dy;
        double t = ((px - x) * dx + (py - y) * dy) / lengthSquared;
        t = Math.max(0, Math.min(1, t));
        double nearestX = x + t * dx;
        double nearestY = y + t * dy;
        return Math.hypot(px - nearestX, py - nearestY) <= tolerance;
    }

    @Override
    public void resize(double factor) throws InvalidShapeException {
        checkFactor(factor);
        double newDx = dx * factor;
        double newDy = dy * factor;
        checkPositive(Math.hypot(newDx, newDy), "length");
        dx = newDx;
        dy = newDy;
    }

    @Override
    public double area() {
        return 0;
    }

    @Override
    public ShapeType getType() {
        return ShapeType.LINE;
    }

    @Override
    public double[] getParams() {
        return new double[] {dx, dy};
    }

    @Override
    public void setParams(double[] params) throws InvalidShapeException {
        requireCount(params, 2);
        checkPositive(Math.hypot(params[0], params[1]), "length");
        dx = params[0];
        dy = params[1];
    }

    @Override
    public void defineByDrag(double x0, double y0, double x1, double y1) throws InvalidShapeException {
        checkPositive(Math.hypot(x1 - x0, y1 - y0), "length");
        this.x = x0;
        this.y = y0;
        this.dx = x1 - x0;
        this.dy = y1 - y0;
    }

    public double getLength() {
        return Math.hypot(dx, dy);
    }
}
