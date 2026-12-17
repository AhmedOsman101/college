package smartpaint.model;

/** Anything that can be moved on the canvas (a Shape, a TextLabel, ...). */
public interface Movable {
    void moveBy(double dx, double dy);
}
