package smartpaint.exceptions;

/**
 * CHECKED exception (extends Exception) for Save / Open problems.
 * Supports exception CHAINING: the original IOException or
 * NumberFormatException is kept as the "cause" and can be read with getCause().
 */
public class DrawingFileException extends Exception {

    public DrawingFileException(String message) {
        super(message);
    }

    public DrawingFileException(String message, Throwable cause) {
        super(message, cause);
    }
}
