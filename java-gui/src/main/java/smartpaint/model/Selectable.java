package smartpaint.model;

/** Anything that can be selected by clicking on it. */
public interface Selectable {
    void setSelected(boolean selected);

    boolean isSelected();
}
