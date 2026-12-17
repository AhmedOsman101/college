package smartpaint.model;

import javafx.scene.canvas.GraphicsContext;
import javafx.scene.paint.Color;
import smartpaint.exceptions.InvalidShapeException;

/** Rectangle: (x, y) is the top-left corner. */
public class RectangleShape extends Shape {

    private double width;
    private double height;

    public RectangleShape(double x, double y, double width, double height,
                          Color fill, Color stroke, double strokeWidth) throws InvalidShapeException {
        super(x, y, fill, stroke, strokeWidth);
        checkPositive(width, "width");
        checkPositive(height, "height");
        this.width = width;
        this.height = height;
    }

    public RectangleShape(double x, double y, double width, double height) throws InvalidShapeException {
        this(x, y, width, height, DEFAULT_FILL, DEFAULT_STROKE, 2);
    }

    @Override
    public void draw(GraphicsContext gc) {
        applyStyle(gc);
        gc.fillRect(x, y, width, height);
        gc.strokeRect(x, y, width, height);
    }

    @Override
    public boolean contains(double px, double py) {
        return px >= x && px <= x + width && py >= y && py <= y + height;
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
        return width * height;
    }

    @Override
    public ShapeType getType() {
        return ShapeType.RECTANGLE;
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

    public double getWidth() {
        return width;
    }

    public double getHeight() {
        return height;
    }
}
