package smartpaint.exceptions;

/**
 * CHECKED exception (extends Exception).
 * Thrown when a shape would get a zero/negative size, or when a resize factor
 * is outside the allowed range 0.1 - 10. The caller is forced to handle it.
 */
public class InvalidShapeException extends Exception {

    public InvalidShapeException(String message) {
        super(message);
    }

    public InvalidShapeException(String message, Throwable cause) {
        super(message, cause);
    }
}
