package smartpaint.model;

import java.util.ArrayList;
import java.util.Collections;
import java.util.List;
import smartpaint.exceptions.ShapeNotSelectedException;

/**
 * The drawing = an ArrayList of Shape. The ORDER of the list is the drawing
 * order (z-order): index 0 is at the back, the last element is on top.
 */
public class Drawing {

    private final ArrayList<Shape> shapes = new ArrayList<>();

    public void add(Shape shape) {
        if (shape == null) {
            throw new IllegalArgumentException("Cannot add an empty shape.");
        }
        shapes.add(shape);
    }

    public boolean remove(Shape shape) {
        return shapes.remove(shape);
    }

    public void clear() {
        shapes.clear();
    }

    /** Read-only view, so other classes cannot change the list by accident. */
    public List<Shape> getShapes() {
        return Collections.unmodifiableList(shapes);
    }

    public int size() {
        return shapes.size();
    }

    /** Makes exactly this shape the selected one (null = select nothing). */
    public void select(Shape shape) {
        deselectAll();
        if (shape != null) {
            shape.setSelected(true);
        }
    }

    public void deselectAll() {
        for (Shape s : shapes) {
            s.setSelected(false);
        }
    }

    public boolean hasSelection() {
        for (Shape s : shapes) {
            if (s.isSelected()) {
                return true;
            }
        }
        return false;
    }

    /** @throws ShapeNotSelectedException (unchecked) if nothing is selected */
    public Shape getSelected() {
        for (Shape s : shapes) {
            if (s.isSelected()) {
                return s;
            }
        }
        throw new ShapeNotSelectedException();
    }

    /** Deletes the selected shape and returns it. */
    public Shape removeSelected() {
        Shape selected = getSelected();
        shapes.remove(selected);
        return selected;
    }

    /**
     * Returns the TOP-MOST shape that contains the point, or null.
     * The loop runs from the END of the list because the last shape was drawn
     * last and therefore lies on top of the others.
     */
    public Shape findShapeAt(double px, double py) {
        for (int i = shapes.size() - 1; i >= 0; i--) {
            if (shapes.get(i).contains(px, py)) {
                return shapes.get(i);
            }
        }
        return null;
    }

    /** Replaces the whole content (used by Open). */
    public void replaceAll(List<Shape> newShapes) {
        shapes.clear();
        shapes.addAll(newShapes);
    }

    /** Collects all shapes of one class into a typed Layer (uses the generic class). */
    public <T extends Shape> Layer<T> layerOf(Class<T> type, String layerName) {
        Layer<T> layer = new Layer<>(layerName);
        for (Shape s : shapes) {
            if (type.isInstance(s)) {
                layer.add(type.cast(s));
            }
        }
        return layer;
    }
}
