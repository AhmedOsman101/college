package smartpaint.model;

import java.util.Locale;
import smartpaint.exceptions.InvalidShapeException;

/**
 * Enum of the shapes the user can draw. Each constant has a label (shown on
 * the toolbar button) and knows how to create a new default shape of its kind.
 *
 * To add a new shape: write the subclass and add ONE constant here.
 */
public enum ShapeType {
    CIRCLE("Circle", (x, y) -> new CircleShape(x, y, 40)),
    RECTANGLE("Rectangle", (x, y) -> new RectangleShape(x, y, 80, 50)),
    LINE("Line", (x, y) -> new LineShape(x, y, 80, 0)),
    TRIANGLE("Triangle", (x, y) -> new TriangleShape(x, y, 80, 70)),
    ELLIPSE("Ellipse", (x, y) -> new EllipseShape(x, y, 50, 30)); // <-- the 5th shape

    /** A factory that may throw InvalidShapeException (constructors validate sizes). */
    @FunctionalInterface
    private interface ShapeFactory {
        Shape make(double x, double y) throws InvalidShapeException;
    }

    private final String label;
    private final ShapeFactory factory;

    ShapeType(String label, ShapeFactory factory) {
        this.label = label;
        this.factory = factory;
    }

    public String getLabel() {
        return label;
    }

    /** Creates a new shape of this type with a default size at (x, y). */
    public Shape create(double x, double y) throws InvalidShapeException {
        return factory.make(x, y);
    }

    /** Converts text from a file ("circle", "CIRCLE ") to a constant. */
    public static ShapeType fromName(String name) {
        return valueOf(name.trim().toUpperCase(Locale.ROOT));
    }
}
