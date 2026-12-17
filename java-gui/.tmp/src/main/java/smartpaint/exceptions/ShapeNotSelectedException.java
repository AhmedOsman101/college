package smartpaint.exceptions;

/**
 * UNCHECKED exception (extends RuntimeException).
 * Thrown when Move / Resize / Recolor / Delete is used while no shape is selected.
 * It is unchecked because it is a user-state problem that can happen almost
 * anywhere, so we do not force every method to declare it.
 */
public class ShapeNotSelectedException extends RuntimeException {

    public ShapeNotSelectedException() {
        super("No shape is selected. Click a shape with the Select tool first.");
    }

    public ShapeNotSelectedException(String message) {
        super(message);
    }
}
