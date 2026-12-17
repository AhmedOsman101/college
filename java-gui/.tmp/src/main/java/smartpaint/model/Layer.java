package smartpaint.model;

import java.util.ArrayList;
import java.util.Collections;
import java.util.Iterator;
import java.util.List;

/**
 * Generic class: a named group that stores shapes of ONE kind T,
 * e.g. Layer&lt;CircleShape&gt; only accepts and returns circles, so no casting is needed.
 */
public class Layer<T extends Shape> implements Iterable<T> {

    private final String name;
    private final ArrayList<T> items = new ArrayList<>();

    public Layer(String name) {
        this.name = name;
    }

    public void add(T item) {
        if (item == null) {
            throw new IllegalArgumentException("Cannot add an empty shape to layer " + name);
        }
        items.add(item);
    }

    public T get(int index) {
        return items.get(index);
    }

    public List<T> getAll() {
        return Collections.unmodifiableList(items);
    }

    public int size() {
        return items.size();
    }

    public String getName() {
        return name;
    }

    /** Sum of the areas of all shapes in this layer. */
    public double totalArea() {
        double sum = 0;
        for (T item : items) {
            sum += item.area();
        }
        return sum;
    }

    @Override
    public Iterator<T> iterator() {
        return items.iterator();
    }
}
