package smartpaint.demo;

import java.io.IOException;
import java.nio.file.Files;
import java.nio.file.Path;
import java.util.List;
import smartpaint.exceptions.DrawingFileException;
import smartpaint.io.DrawingFileManager;
import smartpaint.io.DrawingFileManager.LoadResult;

/**
 * Console evidence for criterion M4: opens a damaged file and prints
 * getMessage() and getCause() of every problem (exception chaining).
 * Run it with: java ... smartpaint.demo.ErrorDemo
 */
public class ErrorDemo {

    public static void main(String[] args) throws Exception {
        Path file = Files.createTempFile("smartpaint-damaged", ".txt");
        Files.write(file, List.of(
                "CIRCLE;120;80;40;#FF0000;#000000;2",      // line 1: good
                "CIRCLE;120;80;abc;#FF0000;#000000;2",     // line 2: radius is not a number
                "HEXAGON;10;10;30;#FF0000;#000000;2",      // line 3: unknown type
                "RECTANGLE;50;50;100;#00FF00;#000000;2",   // line 4: a value is missing
                "TRIANGLE;10;10;60;50;notacolour;#000000;2", // line 5: bad colour
                "CIRCLE;30;30;-5;#FF0000;#000000;2",       // line 6: negative radius
                "LINE;10;10;90;40;#0000FF;#000000;3"));    // line 7: good

        System.out.println("=== Opening a damaged file ===");
        LoadResult result = DrawingFileManager.open(file);
        System.out.println("Shapes read: " + result.shapes().size());
        System.out.println("Problems   : " + result.problems().size());
        for (DrawingFileException problem : result.problems()) {
            System.out.println();
            System.out.println("getMessage(): " + problem.getMessage());
            System.out.println("getCause()  : " + problem.getCause());
        }

        System.out.println();
        System.out.println("=== Opening a file that does not exist ===");
        try {
            DrawingFileManager.open(Path.of("does-not-exist.txt"));
        } catch (DrawingFileException e) {
            System.out.println("getMessage(): " + e.getMessage());
            System.out.println("getCause()  : " + e.getCause());
        }
        Files.deleteIfExists(file);
    }
}
