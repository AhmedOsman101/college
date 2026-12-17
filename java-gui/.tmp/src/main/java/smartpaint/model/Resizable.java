package smartpaint.model;

import smartpaint.exceptions.InvalidShapeException;

/** Anything that can be scaled by a factor (allowed range 0.1 - 10). */
public interface Resizable {
    void resize(double factor) throws InvalidShapeException;
}
