import java.io.FileWriter;
import java.io.IOException;
import java.util.HashMap;
import java.util.TreeMap;

public class JavaBenchmark {

    public static void main(String[] args) {

        final int RECORDS = 10000;

        HashMap<Integer, String> hashMap =
                new HashMap<>();

        TreeMap<Integer, String> treeMap =
                new TreeMap<>();

        StringBuilder csv =
                new StringBuilder();

        csv.append(
            "language,operation,structure,records,time_ms\n"
        );

        // HashMap INSERT

        long start =
                System.nanoTime();

        for(int i = 0; i < RECORDS; i++) {

            hashMap.put(
                i,
                "Student" + i
            );
        }

        long end =
                System.nanoTime();

        double hashInsert =
                (end - start)
                / 1_000_000.0;

        csv.append(
            "Java,insert,HashMap,"
            + RECORDS
            + ","
            + hashInsert
            + "\n"
        );

        // HashMap SEARCH

        start =
                System.nanoTime();

        for(int i = 0; i < RECORDS; i++) {

            hashMap.get(i);
        }

        end =
                System.nanoTime();

        double hashSearch =
                (end - start)
                / 1_000_000.0;

        csv.append(
            "Java,search,HashMap,"
            + RECORDS
            + ","
            + hashSearch
            + "\n"
        );

        // TreeMap INSERT

        start =
                System.nanoTime();

        for(int i = 0; i < RECORDS; i++) {

            treeMap.put(
                i,
                "Student" + i
            );
        }

        end =
                System.nanoTime();

        double treeInsert =
                (end - start)
                / 1_000_000.0;

        csv.append(
            "Java,insert,TreeMap,"
            + RECORDS
            + ","
            + treeInsert
            + "\n"
        );

        // TreeMap TRAVERSAL

        start =
                System.nanoTime();

        for(Integer key :
            treeMap.keySet()) {

            treeMap.get(key);
        }

        end =
                System.nanoTime();

        double treeTraversal =
                (end - start)
                / 1_000_000.0;

        csv.append(
            "Java,traversal,TreeMap,"
            + RECORDS
            + ","
            + treeTraversal
            + "\n"
        );

        try {

            FileWriter writer =
                    new FileWriter(
                        "java_results.csv"
                    );

            writer.write(
                csv.toString()
            );

            writer.close();

            System.out.println(
                "Benchmark completado."
            );

            System.out.println(
                "Archivo generado: java_results.csv"
            );

        }
        catch(IOException e) {

            System.out.println(
                "Error creando CSV."
            );
        }
    }
}