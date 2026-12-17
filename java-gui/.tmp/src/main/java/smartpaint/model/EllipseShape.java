package smartpaint.model;

import javafx.scene.canvas.GraphicsContext;
import javafx.scene.paint.Color;
import smartpaint.exceptions.InvalidShapeException;

/**
 * FIFTH SHAPE (task 1.8 - extensibility proof).
 * Adding it needed only this new class plus ONE new constant in ShapeType.
 * Nothing in Drawing, the canvas code, the toolbar or the save/open code changed.
 * (x, y) is the centre.
 */
public class EllipseShape extends Shape {

    private double radiusX;
    private double radiusY;

    public EllipseShape(double x, double y, double radiusX, double radiusY,
                        Color fill, Color stroke, double strokeWidth) throws InvalidShapeException {
        super(x, y, fill, stroke, strokeWidth);
        checkPositive(radiusX, "horizontal radius");
        checkPositive(radiusY, "vertical radius");
        this.radiusX = radiusX;
        this.radiusY = radiusY;
    }

    public EllipseShape(double x, double y, double radiusX, double radiusY) throws InvalidShapeException {
        this(x, y, radiusX, radiusY, DEFAULT_FILL, DEFAULT_STROKE, 2);
    }

    @Override
    public void draw(GraphicsContext gc) {
        applyStyle(gc);
        gc.fillOval(x - radiusX, y - radiusY, 2 * radiusX, 2 * radiusY);
        gc.strokeOval(x - radiusX, y - radiusY, 2 * radiusX, 2 * radiusY);
    }

    @Override
    public boolean contains(double px, double py) {
        double nx = (px - x) / radiusX;
        double ny = (py - y) / radiusY;
        return nx * nx + ny * ny <= 1;
    }

    @Override
    public void resize(double factor) throws InvalidShapeException {
        checkFactor(factor);
        double rx = radiusX * factor;
        double ry = radiusY * factor;
        checkPositive(rx, "horizontal radius");
        checkPositive(ry, "vertical radius");
        radiusX = rx;
        radiusY = ry;
    }

    @Override
    public double area() {
        return Math.PI * radiusX * radiusY;
    }

    @Override
    public ShapeType getType() {
        return ShapeType.ELLIPSE;
    }

    @Override
    public double[] getParams() {
        return new double[] {radiusX, radiusY};
    }

    @Override
    public void setParams(double[] params) throws InvalidShapeException {
        requireCount(params, 2);
        checkPositive(params[0], "horizontal radius");
        checkPositive(params[1], "vertical radius");
        radiusX = params[0];
        radiusY = params[1];
    }

    /** The drag rectangle is the bounding box of the ellipse. */
    @Override
    public void defineByDrag(double x0, double y0, double x1, double y1) throws InvalidShapeException {
        double rx = Math.abs(x1 - x0) / 2;
        double ry = Math.abs(y1 - y0) / 2;
        checkPositive(rx, "horizontal radius");
        checkPositive(ry, "vertical radius");
        this.x = (x0 + x1) / 2;
        this.y = (y0 + y1) / 2;
        this.radiusX = rx;
        this.radiusY = ry;
    }
}
