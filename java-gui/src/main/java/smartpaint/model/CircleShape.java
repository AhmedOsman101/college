package smartpaint.model;

import javafx.scene.canvas.GraphicsContext;
import javafx.scene.paint.Color;
import smartpaint.exceptions.InvalidShapeException;

/** Circle: (x, y) is the centre. */
public class CircleShape extends Shape {

    private double radius;

    public CircleShape(double x, double y, double radius, Color fill, Color stroke, double strokeWidth)
            throws InvalidShapeException {
        super(x, y, fill, stroke, strokeWidth);
        checkPositive(radius, "radius");
        this.radius = radius;
    }

    public CircleShape(double x, double y, double radius) throws InvalidShapeException {
        this(x, y, radius, DEFAULT_FILL, DEFAULT_STROKE, 2);
    }

    @Override
    public void draw(GraphicsContext gc) {
        applyStyle(gc);
        gc.fillOval(x - radius, y - radius, 2 * radius, 2 * radius);
        gc.strokeOval(x - radius, y - radius, 2 * radius, 2 * radius);
    }

    @Override
    public boolean contains(double px, double py) {
        return Math.hypot(px - x, py - y) <= radius;
    }

    @Override
    public void resize(double factor) throws InvalidShapeException {
        checkFactor(factor);
        double newRadius = radius * factor;
        checkPositive(newRadius, "radius");
        radius = newRadius;
    }

    @Override
    public double area() {
        return Math.PI * radius * radius;
    }

    @Override
    public ShapeType getType() {
        return ShapeType.CIRCLE;
    }

    @Override
    public double[] getParams() {
        return new double[] {radius};
    }

    @Override
    public void setParams(double[] params) throws InvalidShapeException {
        requireCount(params, 1);
        checkPositive(params[0], "radius");
        radius = params[0];
    }

    @Override
    public void defineByDrag(double x0, double y0, double x1, double y1) throws InvalidShapeException {
        double r = Math.hypot(x1 - x0, y1 - y0);
        checkPositive(r, "radius");
        this.x = x0;
        this.y = y0;
        this.radius = r;
    }

    public double getRadius() {
        return radius;
    }
}
