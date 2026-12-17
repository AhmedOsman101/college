package smartpaint.model;

/** What the mouse does on the canvas. The toolbar buttons are built by looping over values(). */
public enum Tool {
    DRAW("Draw", "Drag on the canvas to draw the chosen shape"),
    SELECT("Select", "Click a shape to select it"),
    MOVE("Move", "Drag the selected shape"),
    RESIZE("Resize", "Click: scale the selected shape by the factor in the box"),
    RECOLOR("Recolor", "Click: apply the fill and outline colours to the selected shape");

    private final String label;
    private final String hint;

    Tool(String label, String hint) {
        this.label = label;
        this.hint = hint;
    }

    public String getLabel() {
        return label;
    }

    public String getHint() {
        return hint;
    }
}
