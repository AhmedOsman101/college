package smartpaint.model;

import java.util.Locale;
import javafx.scene.canvas.GraphicsContext;
import javafx.scene.paint.Color;
import smartpaint.exceptions.InvalidShapeException;

/**
 * Abstract base class of every shape in SmartPaint.
 *
 * It holds the data that all shapes share (id, x, y, colours, stroke width,
 * selected) and the concrete behaviour that is identical for every shape
 * (moveBy, setFill, setStroke, toString). What differs between shapes is
 * declared abstract, so every subclass MUST provide it (draw, contains,
 * resize, area, getType ...).
 */
public abstract class Shape implements Movable, Resizable, Colorable, Selectable {

    public static final double MIN_FACTOR = 0.1;
    public static final double MAX_FACTOR = 10.0;

    protected static final Color DEFAULT_FILL = Color.LIGHTBLUE;
    protected static final Color DEFAULT_STROKE = Color.BLACK;
    private static final Color SELECTION_COLOR = Color.DODGERBLUE;

    private static int nextId = 1;

    protected final int id;
    protected double x;
    protected double y;
    protected Color fillColor;
    protected Color strokeColor;
    protected double strokeWidth;
    protected boolean selected;

    /** Subclasses call this with super(...). Invalid values are rejected. */
    protected Shape(double x, double y, Color fillColor, Color strokeColor, double strokeWidth)
            throws InvalidShapeException {
        requireFinite(x, "x");
        requireFinite(y, "y");
        if (fillColor == null || strokeColor == null) {
            throw new InvalidShapeException("Colours must not be empty.");
        }
        checkStrokeWidth(strokeWidth);
        this.id = nextId++;
        this.x = x;
        this.y = y;
        this.fillColor = fillColor;
        this.strokeColor = strokeColor;
        this.strokeWidth = strokeWidth;
        this.selected = false;
    }

    // ------------------------------------------------------------------
    // Abstract methods: every shape must implement these
    // ------------------------------------------------------------------

    /** Paint this shape on the canvas. */
    public abstract void draw(GraphicsContext gc);

    /** True if the point (px, py) is inside / on this shape. */
    public abstract boolean contains(double px, double py);

    /** Scale the shape by a factor (0.1 - 10). */
    @Override
    public abstract void resize(double factor) throws InvalidShapeException;

    /** Area of the shape (a line has area 0). */
    public abstract double area();

    /** The enum constant that describes this kind of shape. */
    public abstract ShapeType getType();

    /** Size values of the shape, used for saving (e.g. {radius} or {width, height}). */
    public abstract double[] getParams();

    /** Restore the size values read from a file. Must validate them. */
    public abstract void setParams(double[] params) throws InvalidShapeException;

    /** Set position and size from a mouse drag from (x0,y0) to (x1,y1). */
    public abstract void defineByDrag(double x0, double y0, double x1, double y1)
            throws InvalidShapeException;

    // ------------------------------------------------------------------
    // Concrete methods shared by all shapes
    // ------------------------------------------------------------------

    @Override
    public void moveBy(double dx, double dy) {
        if (Double.isNaN(dx) || Double.isInfinite(dx) || Double.isNaN(dy) || Double.isInfinite(dy)) {
            throw new IllegalArgumentException("Move distance must be a real number.");
        }
        this.x += dx;
        this.y += dy;
    }

    @Override
    public void setFill(Color color) {
        if (color == null) {
            throw new IllegalArgumentException("Fill colour must not be empty.");
        }
        this.fillColor = color;
    }

    @Override
    public void setStroke(Color color) {
        if (color == null) {
            throw new IllegalArgumentException("Outline colour must not be empty.");
        }
        this.strokeColor = color;
    }

    @Override
    public void setSelected(boolean selected) {
        this.selected = selected;
    }

    @Override
    public boolean isSelected() {
        return selected;
    }

    public void setStrokeWidth(double width) throws InvalidShapeException {
        checkStrokeWidth(width);
        this.strokeWidth = width;
    }

    public int getId() {
        return id;
    }

    public double getX() {
        return x;
    }

    public double getY() {
        return y;
    }

    public Color getFillColor() {
        return fillColor;
    }

    public Color getStrokeColor() {
        return strokeColor;
    }

    public double getStrokeWidth() {
        return strokeWidth;
    }

    @Override
    public String toString() {
        return String.format(Locale.ROOT, "%s #%d at (%.0f, %.0f), area %.1f",
                getType().getLabel(), id, x, y, area());
    }

    /** One line of the save file, e.g. CIRCLE;120;80;40;#FF0000;#000000;2 */
    public String toFileLine() {
        StringBuilder sb = new StringBuilder(getType().name());
        sb.append(';').append(fmt(x)).append(';').append(fmt(y));
        for (double p : getParams()) {
            sb.append(';').append(fmt(p));
        }
        sb.append(';').append(toHex(fillColor));
        sb.append(';').append(toHex(strokeColor));
        sb.append(';').append(fmt(strokeWidth));
        return sb.toString();
    }

    // ------------------------------------------------------------------
    // Helpers for subclasses
    // ------------------------------------------------------------------

    /** Sets the colours / line width; a selected shape gets a blue dashed outline. */
    protected void applyStyle(GraphicsContext gc) {
        gc.setFill(fillColor);
        gc.setStroke(selected ? SELECTION_COLOR : strokeColor);
        gc.setLineWidth(selected ? strokeWidth + 1 : strokeWidth);
        if (selected) {
            gc.setLineDashes(6, 4);
        } else {
            gc.setLineDashes((double[]) null);
        }
    }

    /** Rejects NaN and values outside 0.1 - 10. */
    protected static void checkFactor(double factor) throws InvalidShapeException {
        if (Double.isNaN(factor) || factor < MIN_FACTOR || factor > MAX_FACTOR) {
            throw new InvalidShapeException("Resize factor must be between " + fmt(MIN_FACTOR)
                    + " and " + fmt(MAX_FACTOR) + " (you entered " + fmt(factor) + ").");
        }
    }

    /** Rejects zero, negative, NaN and infinite sizes. */
    protected static void checkPositive(double value, String name) throws InvalidShapeException {
        if (!(value > 0) || Double.isInfinite(value)) {
            throw new InvalidShapeException("Invalid size: " + name
                    + " must be greater than zero (got " + fmt(value) + ").");
        }
    }

    protected static void requireCount(double[] params, int expected) throws InvalidShapeException {
        if (params == null || params.length != expected) {
            throw new InvalidShapeException("Expected " + expected + " size value(s).");
        }
    }

    private static void requireFinite(double value, String name) throws InvalidShapeException {
        if (Double.isNaN(value) || Double.isInfinite(value)) {
            throw new InvalidShapeException(name + " must be a real number.");
        }
    }

    private static void checkStrokeWidth(double width) throws InvalidShapeException {
        if (!(width >= 0) || Double.isInfinite(width)) {
            throw new InvalidShapeException("Outline width must be zero or more (got " + fmt(width) + ").");
        }
    }

    private static String fmt(double v) {
        if (v == Math.rint(v) && Math.abs(v) < 1e15) {
            return Long.toString((long) v);
        }
        return String.format(Locale.ROOT, "%.2f", v);
    }

    private static String toHex(Color c) {
        return String.format(Locale.ROOT, "#%02X%02X%02X",
                (int) Math.round(c.getRed() * 255),
                (int) Math.round(c.getGreen() * 255),
                (int) Math.round(c.getBlue() * 255));
    }
}
