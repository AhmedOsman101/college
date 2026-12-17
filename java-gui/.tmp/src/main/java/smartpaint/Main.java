package smartpaint;

import javafx.application.Application;
import smartpaint.ui.SmartPaintApp;

/**
 * Program entry point. It is a separate class that does NOT extend Application,
 * which avoids the "JavaFX runtime components are missing" error in many IDEs.
 */
public class Main {
    public static void main(String[] args) {
        Application.launch(SmartPaintApp.class, args);
    }
}
