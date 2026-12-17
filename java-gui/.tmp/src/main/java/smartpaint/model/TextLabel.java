package smartpaint.model;

import javafx.scene.canvas.GraphicsContext;
import javafx.scene.paint.Color;

/**
 * A class that is NOT a Shape but still implements two of the interfaces.
 * This is exactly why Movable and Colorable are interfaces: unrelated classes
 * can share a capability without sharing a parent class.
 */
public class TextLabel implements Movable, Colorable {

    private double x;
    private double y;
    private String text;
    private Color fillColor = Color.BLACK;
    private Color strokeColor = Color.BLACK;

    public TextLabel(String text, double x, double y) {
        this.text = text == null ? "" : text;
        this.x = x;
        this.y = y;
    }

    @Override
    public void moveBy(double dx, double dy) {
        x += dx;
        y += dy;
    }

    @Override
    public void setFill(Color color) {
        if (color != null) {
            fillColor = color;
        }
    }

    @Override
    public void setStroke(Color color) {
        if (color != null) {
            strokeColor = color;
        }
    }

    public void draw(GraphicsContext gc) {
        gc.setFill(fillColor);
        gc.setStroke(strokeColor);
        gc.fillText(text, x, y);
    }

    public double getX() {
        return x;
    }

    public double getY() {
        return y;
    }

    public String getText() {
        return text;
    }

    @Override
    public String toString() {
        return "TextLabel \"" + text + "\" at (" + x + ", " + y + ")";
    }
}
