import java.io.BufferedReader;
import java.io.FileReader;
import java.io.IOException;
import java.util.HashMap;

public class Main {

    public static void main(String[] args) throws IOException {

        // HashMap<Clave, Valor>
        HashMap<Integer, Estudiante> estudiantes = new HashMap<>();

        // CARGAR DESDE CSV
        BufferedReader br = new BufferedReader(new FileReader("estudiantes.csv"));
        String linea = br.readLine(); // saltar cabecera

        while ((linea = br.readLine()) != null) {

            String[] partes = linea.split(",");

            int    id       = Integer.parseInt(partes[0].trim());
            String nombre   = partes[1].trim();
            String carrera  = partes[2].trim();
            int    semestre = Integer.parseInt(partes[3].trim());
            double gpa      = Double.parseDouble(partes[4].trim());
            int    habilidad = Integer.parseInt(partes[5].trim());

            if (!estudiantes.containsKey(id)) {
                estudiantes.put(id, new Estudiante(id, nombre, carrera, semestre, gpa, habilidad));
            }
        }

        br.close();

        int totalCargados = estudiantes.size();

        // MOSTRAR HASHMAP
        System.out.println("\n=== ESTUDIANTES CARGADOS ===");

        for (Integer key : estudiantes.keySet()) {

            System.out.println("-------------------");
            System.out.println(estudiantes.get(key));
        }

        // BUSCAR
        int buscarId = 1001;

        System.out.println("\n=== BUSQUEDA ===");

        if (estudiantes.containsKey(buscarId)) {

            Estudiante estudiante = estudiantes.get(buscarId);

            System.out.println("Estudiante encontrado:");
            System.out.println(estudiante);

        } else {

            System.out.println("No existe estudiante con ID " + buscarId);
        }

        // ELIMINAR
        int eliminarId = 1002;

        System.out.println("\n=== ELIMINACION ===");

        if (estudiantes.containsKey(eliminarId)) {

            estudiantes.remove(eliminarId);

            System.out.println("Estudiante con ID " + eliminarId + " eliminado correctamente.");

        } else {

            System.out.println("No existe estudiante con ID " + eliminarId);
        }

        // ESTADISTICAS
        System.out.println("\n=== ESTADISTICAS ===");
        System.out.println("Total estudiantes cargados desde CSV: " + totalCargados);
        System.out.println("Total estudiantes actuales en HashMap: " + estudiantes.size());

        // COMPARACION C++ vs JAVA
        System.out.println("\n=== COMPARACION: C++ (Hash Manual) vs Java (HashMap) ===");
        System.out.println("C++: requiere implementar manualmente la funcion hash, el manejo de");
        System.out.println("     colisiones con listas enlazadas y la gestion de memoria.");
        System.out.println("Java: HashMap abstrae todos esos detalles. El programador solo usa");
        System.out.println("     put(), get() y remove() sin preocuparse por la implementacion interna.");

        System.out.println("\nNombre: Mynor Arias | Carne: 9941-24-18934");
    }
}
