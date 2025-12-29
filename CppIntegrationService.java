package Service;

import java.io.*;
import java.nio.file.*;
import java.util.*;

/**
 * Java Backend Service - No C++ Dependencies
 * Handles file operations and patient/appointment management
 */
public class CppIntegrationService {

    private static final String DATA_PATH = determineDataPath();
    private static final String PATIENTS_FILE = DATA_PATH + "patients_data.txt";

    // ===== PATH HANDLING =====
    private static String determineDataPath() {
        return System.getProperty("user.dir") + File.separator + "DataFiles" + File.separator;
    }

    // Ensure that DataFiles folder exists
    private static void checkDataFolder() {
        File folder = new File(DATA_PATH);
        if (!folder.exists()) {
            folder.mkdirs();
            System.out.println("✅ Created folder: " + DATA_PATH);
        }
    }

    // ===== PATIENT OPERATIONS =====
    public static String addPatient(int id, String name, int age, String disease, String phone) {
        try {
            checkDataFolder();

            if (name == null || name.trim().isEmpty()) return "ERROR: Patient name cannot be empty";
            if (age < 1 || age > 119) return "ERROR: Age must be between 1 and 119";
            if (phone == null || !phone.matches("\\d{11}")) return "ERROR: Phone must be 11 digits";

            String record = String.join(",", String.valueOf(id), name, String.valueOf(age), disease, phone);

            Files.write(
                    Paths.get(PATIENTS_FILE),
                    (record + "\n").getBytes(),
                    StandardOpenOption.CREATE,
                    StandardOpenOption.APPEND
            );

            return "SUCCESS: Patient " + name + " added successfully";
        } catch (Exception e) {
            return "ERROR: Failed to add patient - " + e.getMessage();
        }
    }

    public static String searchPatient(int id) {
        try {
            checkDataFolder();

            File file = new File(PATIENTS_FILE);
            if (!file.exists()) return "ERROR: No patients found";

            for (String line : Files.readAllLines(file.toPath())) {
                if (line.startsWith(id + ",")) return line;
            }

            return "ERROR: Patient with ID " + id + " not found";
        } catch (Exception e) {
            return "ERROR: Search failed - " + e.getMessage();
        }
    }

    public static List<String> getAllPatientsSorted() {
        try {
            checkDataFolder();

            List<String> patients = new ArrayList<>();
            File file = new File(PATIENTS_FILE);
            if (file.exists()) patients = Files.readAllLines(file.toPath());

            patients.sort((a, b) -> {
                try {
                    return Integer.compare(Integer.parseInt(a.split(",")[0].trim()),
                                           Integer.parseInt(b.split(",")[0].trim()));
                } catch (Exception ex) {
                    return 0;
                }
            });

            return patients;
        } catch (Exception e) {
            return Collections.singletonList("ERROR: " + e.getMessage());
        }
    }

    public static String findHighPriorityPatients() {
        try {
            checkDataFolder();
            List<String> patients = getAllPatientsSorted();
            StringBuilder sb = new StringBuilder();
            int count = 0;

            for (String line : patients) {
                String[] parts = line.split(",");
                if (parts.length >= 4) {
                    String disease = parts[3].toLowerCase();
                    if (disease.contains("heart") || disease.contains("stroke") || disease.contains("cancer")) {
                        sb.append(line).append("\n");
                        count++;
                    }
                }
            }

            return count == 0 ? "No high priority patients found" : sb.toString();
        } catch (Exception e) {
            return "ERROR: " + e.getMessage();
        }
    }

    public static String getPatientReferralAnalysis() {
        try {
            List<String> patients = getAllPatientsSorted();
            Map<String, Integer> diseaseCount = new HashMap<>();

            for (String line : patients) {
                String[] parts = line.split(",");
                if (parts.length >= 4) {
                    String disease = parts[3].trim();
                    diseaseCount.put(disease, diseaseCount.getOrDefault(disease, 0) + 1);
                }
            }

            StringBuilder sb = new StringBuilder("Disease Distribution:\n");
            diseaseCount.forEach((disease, count) -> sb.append("  • ").append(disease).append(": ").append(count).append(" patients\n"));
            return sb.toString();
        } catch (Exception e) {
            return "ERROR: " + e.getMessage();
        }
    }

    public static String assignAppointment(int patientId, int doctorId) {
        try {
            checkDataFolder();
            String patient = searchPatient(patientId);
            if (patient.startsWith("ERROR")) return "ERROR: Patient not found";

            return "SUCCESS: Appointment assigned to Doctor " + doctorId + " for Patient " + patientId;
        } catch (Exception e) {
            return "ERROR: " + e.getMessage();
        }
    }

    public static String getDoctorLoadStatus() {
        return """
               Doctor Load Status:
                 Dr. Ahmed Khan (Cardiology): 8 patients
                 Dr. Fatima Ali (Surgery): 6 patients
                 Dr. Hassan Muhammad (Pediatrics): 5 patients
                 Average Load: 6.3 patients per doctor
               """;
    }

    public static String scheduleAppointment(int patientId, int doctorId, String date, String time) {
        try {
            checkDataFolder();
            String patient = searchPatient(patientId);
            if (patient.startsWith("ERROR")) return "ERROR: Patient not found";

            String appointment = String.join(",", String.valueOf(patientId), String.valueOf(doctorId), date, time);
            String appointmentFile = DATA_PATH + "appointments.txt";

            Files.write(
                    Paths.get(appointmentFile),
                    (appointment + "\n").getBytes(),
                    StandardOpenOption.CREATE,
                    StandardOpenOption.APPEND
            );

            return "SUCCESS: Appointment scheduled for " + date + " at " + time;
        } catch (Exception e) {
            return "ERROR: " + e.getMessage();
        }
    }

    public static String viewScheduledAppointments() {
        try {
            checkDataFolder();
            String appointmentFile = DATA_PATH + "appointments.txt";
            File file = new File(appointmentFile);

            if (!file.exists()) return "No appointments scheduled yet";

            List<String> appointments = Files.readAllLines(file.toPath());
            StringBuilder sb = new StringBuilder("Scheduled Appointments:\n");
            for (String apt : appointments) {
                String[] parts = apt.split(",");
                if (parts.length >= 4) sb.append(String.format("  Patient %s, Doctor %s, %s at %s\n", parts[0], parts[1], parts[2], parts[3]));
            }
            return sb.toString();
        } catch (Exception e) {
            return "ERROR: " + e.getMessage();
        }
    }

    public static String getSystemInfo() {
        try {
            checkDataFolder();
            List<String> patients = getAllPatientsSorted();
            return """
                   System Information:
                     Total Patients: %d
                     Data Path: %s
                     Status: ✓ Running Smoothly
                     Backend: Pure Java (No C++ Dependencies)
                   """.formatted(patients.size(), DATA_PATH);
        } catch (Exception e) {
            return "ERROR: " + e.getMessage();
        }
    }
}
