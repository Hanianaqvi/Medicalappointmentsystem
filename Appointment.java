package model;

/**
 * Represents an Appointment between a patient and a doctor.
 */
public class Appointment {

    private int appointmentId;
    private int patientId;
    private int doctorId;
    private String date;
    private String timeSlot;
    private String status;

    /**
     * Default constructor.
     */
    public Appointment() {
        // Default constructor
    }

    /**
     * Creates a new Appointment with all details.
     */
    public Appointment(int appointmentId, int patientId, int doctorId,
                       String date, String timeSlot, String status) {
        this.appointmentId = appointmentId;
        this.patientId = patientId;
        this.doctorId = doctorId;
        this.date = date;
        this.timeSlot = timeSlot;
        this.status = status;
    }

    // Getters and Setters
    public int getAppointmentId() { return appointmentId; }
    public void setAppointmentId(int appointmentId) { this.appointmentId = appointmentId; }

    public int getPatientId() { return patientId; }
    public void setPatientId(int patientId) { this.patientId = patientId; }

    public int getDoctorId() { return doctorId; }
    public void setDoctorId(int doctorId) { this.doctorId = doctorId; }

    public String getDate() { return date; }
    public void setDate(String date) { this.date = date; }

    public String getTimeSlot() { return timeSlot; }
    public void setTimeSlot(String timeSlot) { this.timeSlot = timeSlot; }

    public String getStatus() { return status; }
    public void setStatus(String status) { this.status = status; }

    @Override
    public String toString() {
        return String.format(
            "Appointment #%d | Patient ID: %d | Doctor ID: %d | Date: %s | Time: %s | Status: %s",
            appointmentId, patientId, doctorId, date, timeSlot, status
        );
    }
}
