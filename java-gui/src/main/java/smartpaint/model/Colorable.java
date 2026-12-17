package smartpaint.model;

import javafx.scene.paint.Color;

/** Anything that has a fill colour and an outline colour. */
public interface Colorable {
    void setFill(Color color);

    void setStroke(Color color);
}
