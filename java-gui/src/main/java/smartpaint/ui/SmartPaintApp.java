package smartpaint.ui;

import java.io.File;
import java.util.EnumMap;
import java.util.List;
import javafx.application.Application;
import javafx.geometry.Insets;
import javafx.geometry.Orientation;
import javafx.geometry.Pos;
import javafx.scene.Cursor;
import javafx.scene.Scene;
import javafx.scene.canvas.Canvas;
import javafx.scene.canvas.GraphicsContext;
import javafx.scene.control.Button;
import javafx.scene.control.ColorPicker;
import javafx.scene.control.Label;
import javafx.scene.control.Separator;
import javafx.scene.control.TextField;
import javafx.scene.control.ToggleButton;
import javafx.scene.control.ToggleGroup;
import javafx.scene.input.MouseEvent;
import javafx.scene.input.ScrollEvent;
import javafx.scene.layout.BorderPane;
import javafx.scene.layout.HBox;
import javafx.scene.paint.Color;
import javafx.stage.FileChooser;
import javafx.stage.Stage;
import smartpaint.exceptions.DrawingFileException;
import smartpaint.exceptions.InvalidShapeException;
import smartpaint.exceptions.ShapeNotSelectedException;
import smartpaint.io.DrawingFileManager;
import smartpaint.model.Colorable;
import smartpaint.model.Drawing;
import smartpaint.model.Movable;
import smartpaint.model.Resizable;
import smartpaint.model.Shape;
import smartpaint.model.ShapeType;
import smartpaint.model.Tool;

/** SmartPaint main window: BorderPane = toolbar (top), canvas (centre), status label (bottom). */
public class SmartPaintApp extends Application {

  private static final double CANVAS_WIDTH = 1150;
  private static final double CANVAS_HEIGHT = 560;
  private static final double RESIZE_MIN_DRAG_DISTANCE = 10.0;
  private static final double SCROLL_RESIZE_FACTOR = 1.1;

  private final Drawing drawing = new Drawing();
  private final EnumMap<Tool, ToggleButton> toolButtons = new EnumMap<>(Tool.class);

  private Stage stage;
  private Canvas canvas;
  private Label status;
  private ColorPicker fillPicker;
  private ColorPicker strokePicker;
  private TextField factorField;

  private Tool currentTool = Tool.DRAW;
  private ShapeType currentType = ShapeType.CIRCLE;

  private Shape preview;      // the shape being drawn right now
  private double startX;
  private double startY;
  private double lastX;
  private double lastY;

  private double resizeAnchorX;
  private double resizeAnchorY;
  private double resizeLastDistance;
  private boolean resizeDragged;

  @Override
  public void start(Stage primaryStage) {
    this.stage = primaryStage;

    canvas = new Canvas(CANVAS_WIDTH, CANVAS_HEIGHT);
    status = new Label();
    status.setPadding(new Insets(6, 10, 6, 10));
    status.setMaxWidth(Double.MAX_VALUE);

    BorderPane root = new BorderPane();
    root.setTop(buildToolbar());
    root.setCenter(canvas);
    root.setBottom(status);

    canvas.setOnMousePressed(this::handlePressed);
    canvas.setOnMouseDragged(this::handleDragged);
    canvas.setOnMouseReleased(this::handleReleased);
    canvas.setOnScroll(this::handleScrolled);

    showInfo("Ready. Pick a shape, then drag on the canvas to draw it.");
    redraw();

    stage.setTitle("SmartPaint - BrightKids Software");
    stage.setScene(new Scene(root));
    stage.show();
  }

  // ------------------------------------------------------------------
  // Toolbar (buttons are created by looping over the enums)
  // ------------------------------------------------------------------

  private HBox buildToolbar() {
    HBox toolbar = new HBox(8);
    toolbar.setPadding(new Insets(8));
    toolbar.setAlignment(Pos.CENTER_LEFT);

    // one button per ShapeType
    ToggleGroup shapeGroup = new ToggleGroup();
    for (ShapeType type : ShapeType.values()) {
      ToggleButton button = new ToggleButton(type.getLabel());
      button.setToggleGroup(shapeGroup);
      button.setOnAction(e -> handleShapeButton(type));
      if (type == currentType) {
        button.setSelected(true);
      }
      toolbar.getChildren().add(button);
    }

    toolbar.getChildren().add(new Separator(Orientation.VERTICAL));

    // one button per Tool
    ToggleGroup toolGroup = new ToggleGroup();
    for (Tool tool : Tool.values()) {
      ToggleButton button = new ToggleButton(tool.getLabel());
      button.setToggleGroup(toolGroup);
      button.setOnAction(e -> handleToolButton(tool));
      toolButtons.put(tool, button);
      toolbar.getChildren().add(button);
    }
    toolButtons.get(Tool.DRAW).setSelected(true);

    toolbar.getChildren().add(new Separator(Orientation.VERTICAL));

    fillPicker = new ColorPicker(Color.LIGHTBLUE);
    strokePicker = new ColorPicker(Color.BLACK);
    fillPicker.setPrefWidth(95);
    strokePicker.setPrefWidth(95);
    toolbar.getChildren().addAll(new Label("Fill"), fillPicker, new Label("Outline"), strokePicker);

    factorField = new TextField("1.0");
    factorField.setPrefWidth(55);
    factorField.setPromptText("factor");
    factorField.setOnAction(e -> handleFactorField());
    toolbar.getChildren().addAll(new Label("Factor"), factorField);

    Button deleteButton = new Button("Delete");
    deleteButton.setOnAction(e -> handleDelete());
    Button saveButton = new Button("Save");
    saveButton.setOnAction(e -> handleSave());
    Button openButton = new Button("Open");
    openButton.setOnAction(e -> handleOpen());
    toolbar.getChildren().addAll(new Separator(Orientation.VERTICAL), deleteButton, saveButton, openButton);

    return toolbar;
  }

  // ------------------------------------------------------------------
  // Mouse events: every handler has try / catch / finally
  // ------------------------------------------------------------------

  private void handlePressed(MouseEvent e) {
    try {
      double x = e.getX();
      double y = e.getY();
      startX = x;
      startY = y;
      lastX = x;
      lastY = y;
      resizeDragged = false;

      switch (currentTool) {
        case DRAW -> {
            preview = currentType.create(x, y);
            preview.setFill(fillPicker.getValue());
            preview.setStroke(strokePicker.getValue());
            showInfo("Drag to set the size of the " + currentType.getLabel() + ", then release.");
          }
        case SELECT -> {
            Shape hit = drawing.findShapeAt(x, y);
            drawing.select(hit);
            showInfo(hit == null ? "No shape here - nothing selected." : "Selected: " + hit);
          }
        case MOVE -> {
            selectIfHit(x, y);
            Shape selected = drawing.getSelected(); // throws if nothing is selected
            showInfo("Moving: " + selected);
          }
        case RESIZE -> {
            Shape hit = drawing.findShapeAt(x, y);
            if (hit != null) {
              drawing.select(hit);
            }
            Shape selected = drawing.getSelected(); // throws if nothing is selected
            resizeAnchorX = selected.getX();
            resizeAnchorY = selected.getY();
            resizeLastDistance = Math.max(
                Math.hypot(x - resizeAnchorX, y - resizeAnchorY),
                RESIZE_MIN_DRAG_DISTANCE);
            showInfo("Resizing: " + selected + ". Drag or scroll to resize, or click to use the factor.");
          }
        case RECOLOR -> {
            selectIfHit(x, y);
            Colorable target = drawing.getSelected();
            target.setFill(fillPicker.getValue());
            target.setStroke(strokePicker.getValue());
            showInfo("Colors changed.");
          }
      }
    } catch (InvalidShapeException ex) {
      showError(ex.getMessage());
    } catch (ShapeNotSelectedException ex) {
      showError(ex.getMessage());
    } catch (RuntimeException ex) {
      showError("Something went wrong: " + ex.getMessage());
    } finally {
      resetCursorAndRedraw();
    }
  }

  private void handleDragged(MouseEvent e) {
    try {
      double x = e.getX();
      double y = e.getY();

      switch (currentTool) {
        case DRAW -> {
            if (preview != null && Math.hypot(x - startX, y - startY) >= 2.0) {
              try {
                preview.defineByDrag(startX, startY, x, y);
              } catch (InvalidShapeException tooSmall) {
                // still too small while dragging: keep the last good size
              }
            }
          }
        case SELECT -> {
            // SELECT only changes the selection on press; dragging must not move the shape.
          }
        case MOVE -> moveSelected(x - lastX, y - lastY);
        case RESIZE -> {
            if (Math.hypot(x - startX, y - startY) >= 2.0) {
              Resizable target = drawing.getSelected(); // throws if nothing is selected
              resizeDragged = true;
              double distance = Math.hypot(x - resizeAnchorX, y - resizeAnchorY);
              double factor = distance / resizeLastDistance;
              factor = Math.max(Shape.MIN_FACTOR, Math.min(Shape.MAX_FACTOR, factor));
              if (factor != 1.0) {
                target.resize(factor);
                showInfo("Resized by drag: " + target);
              }
              resizeLastDistance = Math.max(distance, RESIZE_MIN_DRAG_DISTANCE);
            }
          }
          default -> {
            // RECOLOR acts on a click only
          }
      }
      lastX = x;
      lastY = y;
    } catch (InvalidShapeException ex) {
      showError(ex.getMessage());
    } catch (ShapeNotSelectedException ex) {
      showError(ex.getMessage());
    } catch (RuntimeException ex) {
      showError("Something went wrong: " + ex.getMessage());
    } finally {
      resetCursorAndRedraw();
    }
  }

  private void handleReleased(MouseEvent e) {
    try {
      if (currentTool == Tool.DRAW && preview != null) {
        double distance = Math.hypot(e.getX() - startX, e.getY() - startY);
        if (distance < 2.0) {
          // A click (or tiny jitter): keep the default-size preview.
          drawing.add(preview);
          drawing.select(preview);
          showInfo("Added: " + preview);
        } else {
          preview.defineByDrag(startX, startY, e.getX(), e.getY()); // throws if size is zero
          drawing.add(preview);
          drawing.select(preview);
          showInfo("Added: " + preview);
        }
      } else if (currentTool == Tool.RESIZE && !resizeDragged) {
        applyResize();
      }
    } catch (InvalidShapeException ex) {
      showError(ex.getMessage() + (currentTool == Tool.DRAW ? " Drag to draw a shape." : ""));
    } catch (ShapeNotSelectedException ex) {
      showError(ex.getMessage());
    } catch (RuntimeException ex) {
      showError("Something went wrong: " + ex.getMessage());
    } finally {
      preview = null;
      resetCursorAndRedraw();
    }
  }

  private void handleScrolled(ScrollEvent e) {
    try {
      if (currentTool != Tool.RESIZE || e.getDeltaY() == 0) {
        return;
      }
      Resizable target = drawing.getSelected(); // throws if nothing is selected
      double factor = e.getDeltaY() > 0 ? SCROLL_RESIZE_FACTOR : 1.0 / SCROLL_RESIZE_FACTOR;
      target.resize(factor);
      showInfo((factor > 1.0 ? "Enlarged: " : "Shrunk: ") + target);
      e.consume();
    } catch (InvalidShapeException ex) {
      showError(ex.getMessage());
    } catch (ShapeNotSelectedException ex) {
      showError(ex.getMessage());
    } catch (RuntimeException ex) {
      showError("Something went wrong: " + ex.getMessage());
    } finally {
      resetCursorAndRedraw();
    }
  }

  // ------------------------------------------------------------------
  // Toolbar actions
  // ------------------------------------------------------------------

  /** Enter in the factor box only validates the value; the Resize click applies it once. */
  private void handleFactorField() {
    try {
      double factor = parseFactor();
      showInfo("Resize factor " + factor + " confirmed. Click a shape to apply it once.");
    } catch (InvalidShapeException ex) {
      showError(ex.getMessage());
    } catch (RuntimeException ex) {
      showError("Something went wrong: " + ex.getMessage());
    } finally {
      resetCursorAndRedraw();
    }
  }

  private void handleDelete() {
    try {
      Shape removed = drawing.removeSelected(); // throws if nothing is selected
      showInfo("Deleted: " + removed);
    } catch (ShapeNotSelectedException ex) {
      showError(ex.getMessage());
    } catch (RuntimeException ex) {
      showError("Something went wrong: " + ex.getMessage());
    } finally {
      resetCursorAndRedraw();
    }
  }

  private void handleShapeButton(ShapeType type) {
    try {
      currentType = type;
      currentTool = Tool.DRAW;
      toolButtons.get(Tool.DRAW).setSelected(true);
      showInfo("Drawing " + type.getLabel() + ": drag on the canvas.");
    } catch (RuntimeException ex) {
      showError("Something went wrong: " + ex.getMessage());
    } finally {
      resetCursorAndRedraw();
    }
  }

  private void handleToolButton(Tool tool) {
    try {
      currentTool = tool;
      showInfo(tool.getLabel() + ": " + tool.getHint());
    } catch (RuntimeException ex) {
      showError("Something went wrong: " + ex.getMessage());
    } finally {
      resetCursorAndRedraw();
    }
  }

  private void handleSave() {
    try {
      FileChooser chooser = createChooser("Save drawing");
      File file = chooser.showSaveDialog(stage);
      if (file == null) {
        showInfo("Save cancelled.");
        return;
      }
      stage.getScene().setCursor(Cursor.WAIT);
      DrawingFileManager.save(drawing, file.toPath());
      showInfo("Saved " + drawing.size() + " shape(s) to " + file.getName());
    } catch (DrawingFileException ex) {
      showError(describe(ex));
    } catch (RuntimeException ex) {
      showError("Something went wrong: " + ex.getMessage());
    } finally {
      resetCursorAndRedraw();
    }
  }

  private void handleOpen() {
    try {
      FileChooser chooser = createChooser("Open drawing");
      File file = chooser.showOpenDialog(stage);
      if (file == null) {
        showInfo("Open cancelled.");
        return;
      }
      stage.getScene().setCursor(Cursor.WAIT);
      DrawingFileManager.LoadResult result = DrawingFileManager.open(file.toPath());
      List<DrawingFileException> problems = result.problems();

      if (result.shapes().isEmpty() && !problems.isEmpty()) {
        showError("No valid shapes found. " + problems.get(0).getMessage());
        return;
      }
      drawing.replaceAll(result.shapes());
      if (problems.isEmpty()) {
        showInfo("Opened " + result.shapes().size() + " shape(s) from " + file.getName());
      } else {
        for (DrawingFileException p : problems) {
          System.err.println(p.getMessage());
        }
        showError("Opened " + result.shapes().size() + " shape(s), skipped " + problems.size()
          + " bad line(s). First problem: " + problems.get(0).getMessage());
      }
    } catch (DrawingFileException ex) {
      showError(describe(ex));
    } catch (RuntimeException ex) {
      showError("Something went wrong: " + ex.getMessage());
    } finally {
      resetCursorAndRedraw();
    }
  }

  // ------------------------------------------------------------------
  // Helpers
  // ------------------------------------------------------------------

  private void selectIfHit(double x, double y) {
    Shape hit = drawing.findShapeAt(x, y);
    if (hit != null) {
      drawing.select(hit);
    }
  }

  /** Works only through the Movable interface (polymorphism). */
  private void moveSelected(double dx, double dy) {
    Movable target = drawing.getSelected();
    target.moveBy(dx, dy);
  }

  /** Works only through the Resizable interface (polymorphism). */
  private void applyResize() throws InvalidShapeException {
    Resizable target = drawing.getSelected();
    double factor = parseFactor();
    target.resize(factor);
    showInfo("Resized by " + factor + ": " + target);
  }

  /** Validates the text box: the text must be a number. */
  private double parseFactor() throws InvalidShapeException {
    try {
      return Double.parseDouble(factorField.getText().trim());
    } catch (NumberFormatException ex) {
      throw new InvalidShapeException(
        "The resize factor must be a number between 0.1 and 10, for example 1.5.", ex);
    }
  }

  private FileChooser createChooser(String title) {
    FileChooser chooser = new FileChooser();
    chooser.setTitle(title);
    chooser.getExtensionFilters().add(new FileChooser.ExtensionFilter("SmartPaint text files", "*.txt"));
    return chooser;
  }

  private static String describe(DrawingFileException ex) {
    Throwable cause = ex.getCause();
    return cause == null ? ex.getMessage() : ex.getMessage() + " (" + cause.getMessage() + ")";
  }

  /** Redraw: ONE loop; each shape paints itself (polymorphism). */
  private void redraw() {
    GraphicsContext gc = canvas.getGraphicsContext2D();
    gc.setFill(Color.WHITE);
    gc.fillRect(0, 0, canvas.getWidth(), canvas.getHeight());
    for (Shape shape : drawing.getShapes()) {
      shape.draw(gc);
    }
    if (preview != null) {
      preview.draw(gc);
    }
  }

  private void resetCursorAndRedraw() {
    canvas.setCursor(Cursor.DEFAULT);
    if (stage != null && stage.getScene() != null) {
      stage.getScene().setCursor(Cursor.DEFAULT);
    }
    redraw();
  }

  private void showInfo(String message) {
    status.setStyle("-fx-text-fill: #1b5e20;");
    status.setText(message);
  }

  private void showError(String message) {
    status.setStyle("-fx-text-fill: #b00020; -fx-font-weight: bold;");
    status.setText(message);
  }
}
