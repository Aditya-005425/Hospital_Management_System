#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <sstream>
#include <ctime>
#include <iomanip>
#include <map>
#include <algorithm>

// Struct definitions
struct Patient {
    std::string id;
    std::string name;
    int age;
    std::string gender;
    std::string contact;
    std::string address;
    std::string blood_type;
    std::string emergency_contact;
};

struct Doctor {
    std::string id;
    std::string name;
    std::string specialty;
    std::string contact;
    std::string schedule; // Days and hours available
};

struct Appointment {
    std::string id;
    std::string patient_id;
    std::string doctor_id;
    std::string date;
    std::string time;
    std::string status; // Scheduled, Completed, Cancelled
};

struct MedicalRecord {
    std::string id;
    std::string patient_id;
    std::string doctor_id;
    std::string date;
    std::string diagnosis;
    std::string treatment;
    std::string notes;
};

struct Bill {
    std::string id;
    std::string patient_id;
    std::string date;
    double consultation_fee;
    double medication_fee;
    double lab_fee;
    double other_charges;
    double total_amount;
    std::string payment_status; // Paid, Pending
};

// Helper Functions
std::string generateID(const std::string& prefix) {
    // Generate a unique ID with prefix + timestamp
    auto t = std::time(nullptr);
    auto tm = *std::localtime(&t);
    std::stringstream ss;
    ss << prefix << std::put_time(&tm, "%Y%m%d%H%M%S");
    return ss.str();
}

std::string getCurrentDate() {
    auto t = std::time(nullptr);
    auto tm = *std::localtime(&t);
    std::stringstream ss;
    ss << std::put_time(&tm, "%Y-%m-%d");
    return ss.str();
}

bool fileExists(const std::string& filename) {
    std::ifstream file(filename);
    return file.good();
}

void initializeFile(const std::string& filename, const std::string& header) {
    if (!fileExists(filename)) {
        std::ofstream file(filename);
        file << header << std::endl;
        file.close();
    }
}

void initializeFiles() {
    initializeFile("patients.txt", "id,name,age,gender,contact,address,blood_type,emergency_contact");
    initializeFile("doctors.txt", "id,name,specialty,contact,schedule");
    initializeFile("appointments.txt", "id,patient_id,doctor_id,date,time,status");
    initializeFile("medical_history.txt", "id,patient_id,doctor_id,date,diagnosis,treatment,notes");
    initializeFile("bills.txt", "id,patient_id,date,consultation_fee,medication_fee,lab_fee,other_charges,total_amount,payment_status");
}

// Patient Module
void addPatient(const Patient& patient) {
    std::ofstream file("patients.txt", std::ios::app);
    file << patient.id << "," 
         << patient.name << "," 
         << patient.age << "," 
         << patient.gender << "," 
         << patient.contact << "," 
         << patient.address << "," 
         << patient.blood_type << "," 
         << patient.emergency_contact << std::endl;
    file.close();
    std::cout << "Patient added successfully with ID: " << patient.id << std::endl;
}

std::vector<Patient> getAllPatients() {
    std::vector<Patient> patients;
    std::ifstream file("patients.txt");
    std::string line;
    
    // Skip header
    std::getline(file, line);
    
    while (std::getline(file, line)) {
        std::stringstream ss(line);
        std::string item;
        Patient patient;
        
        std::getline(ss, patient.id, ',');
        std::getline(ss, patient.name, ',');
        std::string age_str;
        std::getline(ss, age_str, ',');
        patient.age = std::stoi(age_str);
        std::getline(ss, patient.gender, ',');
        std::getline(ss, patient.contact, ',');
        std::getline(ss, patient.address, ',');
        std::getline(ss, patient.blood_type, ',');
        std::getline(ss, patient.emergency_contact, ',');
        
        patients.push_back(patient);
    }
    file.close();
    return patients;
}

Patient getPatientById(const std::string& id) {
    std::vector<Patient> patients = getAllPatients();
    for (const auto& patient : patients) {
        if (patient.id == id) {
            return patient;
        }
    }
    // Return empty patient if not found
    return Patient();
}

// Doctor Module
void addDoctor(const Doctor& doctor) {
    std::ofstream file("doctors.txt", std::ios::app);
    file << doctor.id << "," 
         << doctor.name << "," 
         << doctor.specialty << "," 
         << doctor.contact << "," 
         << doctor.schedule << std::endl;
    file.close();
    std::cout << "Doctor added successfully with ID: " << doctor.id << std::endl;
}

std::vector<Doctor> getAllDoctors() {
    std::vector<Doctor> doctors;
    std::ifstream file("doctors.txt");
    std::string line;
    
    // Skip header
    std::getline(file, line);
    
    while (std::getline(file, line)) {
        std::stringstream ss(line);
        std::string item;
        Doctor doctor;
        
        std::getline(ss, doctor.id, ',');
        std::getline(ss, doctor.name, ',');
        std::getline(ss, doctor.specialty, ',');
        std::getline(ss, doctor.contact, ',');
        std::getline(ss, doctor.schedule, ',');
        
        doctors.push_back(doctor);
    }
    file.close();
    return doctors;
}

Doctor getDoctorById(const std::string& id) {
    std::vector<Doctor> doctors = getAllDoctors();
    for (const auto& doctor : doctors) {
        if (doctor.id == id) {
            return doctor;
        }
    }
    // Return empty doctor if not found
    return Doctor();
}

// Appointment Module
void addAppointment(const Appointment& appointment) {
    std::ofstream file("appointments.txt", std::ios::app);
    file << appointment.id << "," 
         << appointment.patient_id << "," 
         << appointment.doctor_id << "," 
         << appointment.date << "," 
         << appointment.time << "," 
         << appointment.status << std::endl;
    file.close();
    std::cout << "Appointment booked successfully with ID: " << appointment.id << std::endl;
}

std::vector<Appointment> getAllAppointments() {
    std::vector<Appointment> appointments;
    std::ifstream file("appointments.txt");
    std::string line;
    
    // Skip header
    std::getline(file, line);
    
    while (std::getline(file, line)) {
        std::stringstream ss(line);
        std::string item;
        Appointment appointment;
        
        std::getline(ss, appointment.id, ',');
        std::getline(ss, appointment.patient_id, ',');
        std::getline(ss, appointment.doctor_id, ',');
        std::getline(ss, appointment.date, ',');
        std::getline(ss, appointment.time, ',');
        std::getline(ss, appointment.status, ',');
        
        appointments.push_back(appointment);
    }
    file.close();
    return appointments;
}

std::vector<Appointment> getAppointmentsByPatientId(const std::string& patient_id) {
    std::vector<Appointment> all_appointments = getAllAppointments();
    std::vector<Appointment> patient_appointments;
    
    for (const auto& appointment : all_appointments) {
        if (appointment.patient_id == patient_id) {
            patient_appointments.push_back(appointment);
        }
    }
    
    return patient_appointments;
}

bool isDoctorAvailable(const std::string& doctor_id, const std::string& date, const std::string& time) {
    std::vector<Appointment> all_appointments = getAllAppointments();
    
    for (const auto& appointment : all_appointments) {
        if (appointment.doctor_id == doctor_id && 
            appointment.date == date && 
            appointment.time == time &&
            appointment.status != "Cancelled") {
            return false;
        }
    }
    
    return true;
}

// Medical Record Module
void addMedicalRecord(const MedicalRecord& record) {
    std::ofstream file("medical_history.txt", std::ios::app);
    file << record.id << "," 
         << record.patient_id << "," 
         << record.doctor_id << "," 
         << record.date << "," 
         << record.diagnosis << "," 
         << record.treatment << "," 
         << record.notes << std::endl;
    file.close();
    std::cout << "Medical record added successfully with ID: " << record.id << std::endl;
}

std::vector<MedicalRecord> getMedicalRecordsByPatientId(const std::string& patient_id) {
    std::vector<MedicalRecord> records;
    std::ifstream file("medical_history.txt");
    std::string line;
    
    // Skip header
    std::getline(file, line);
    
    while (std::getline(file, line)) {
        std::stringstream ss(line);
        std::string item;
        MedicalRecord record;
        
        std::getline(ss, record.id, ',');
        std::getline(ss, record.patient_id, ',');
        std::getline(ss, record.doctor_id, ',');
        std::getline(ss, record.date, ',');
        std::getline(ss, record.diagnosis, ',');
        std::getline(ss, record.treatment, ',');
        std::getline(ss, record.notes, ',');
        
        if (record.patient_id == patient_id) {
            records.push_back(record);
        }
    }
    file.close();
    return records;
}

// Billing Module
void addBill(const Bill& bill) {
    std::ofstream file("bills.txt", std::ios::app);
    file << bill.id << "," 
         << bill.patient_id << "," 
         << bill.date << "," 
         << bill.consultation_fee << "," 
         << bill.medication_fee << "," 
         << bill.lab_fee << "," 
         << bill.other_charges << "," 
         << bill.total_amount << "," 
         << bill.payment_status << std::endl;
    file.close();
    std::cout << "Bill generated successfully with ID: " << bill.id << std::endl;
}

std::vector<Bill> getBillsByPatientId(const std::string& patient_id) {
    std::vector<Bill> bills;
    std::ifstream file("bills.txt");
    std::string line;
    
    // Skip header
    std::getline(file, line);
    
    while (std::getline(file, line)) {
        std::stringstream ss(line);
        std::string item;
        Bill bill;
        
        std::getline(ss, bill.id, ',');
        std::getline(ss, bill.patient_id, ',');
        std::getline(ss, bill.date, ',');
        
        std::string temp;
        std::getline(ss, temp, ',');
        bill.consultation_fee = std::stod(temp);
        
        std::getline(ss, temp, ',');
        bill.medication_fee = std::stod(temp);
        
        std::getline(ss, temp, ',');
        bill.lab_fee = std::stod(temp);
        
        std::getline(ss, temp, ',');
        bill.other_charges = std::stod(temp);
        
        std::getline(ss, temp, ',');
        bill.total_amount = std::stod(temp);
        
        std::getline(ss, bill.payment_status, ',');
        
        if (bill.patient_id == patient_id) {
            bills.push_back(bill);
        }
    }
    file.close();
    return bills;
}

// Command Processing
void processCommand(const std::string& command, const std::vector<std::string>& args) {
    if (command == "add_patient") {
        if (args.size() >= 7) {
            Patient patient;
            patient.id = generateID("PAT");
            patient.name = args[0];
            patient.age = std::stoi(args[1]);
            patient.gender = args[2];
            patient.contact = args[3];
            patient.address = args[4];
            patient.blood_type = args[5];
            patient.emergency_contact = args[6];
            addPatient(patient);
        } else {
            std::cout << "Error: Insufficient arguments for add_patient" << std::endl;
        }
    }
    else if (command == "list_patients") {
        std::vector<Patient> patients = getAllPatients();
        std::cout << "List of all patients:" << std::endl;
        for (const auto& patient : patients) {
            std::cout << "ID: " << patient.id << ", Name: " << patient.name 
                      << ", Age: " << patient.age << ", Gender: " << patient.gender << std::endl;
        }
    }
    else if (command == "get_patient") {
        if (args.size() >= 1) {
            Patient patient = getPatientById(args[0]);
            if (!patient.id.empty()) {
                std::cout << "Patient details:" << std::endl;
                std::cout << "ID: " << patient.id << std::endl;
                std::cout << "Name: " << patient.name << std::endl;
                std::cout << "Age: " << patient.age << std::endl;
                std::cout << "Gender: " << patient.gender << std::endl;
                std::cout << "Contact: " << patient.contact << std::endl;
                std::cout << "Address: " << patient.address << std::endl;
                std::cout << "Blood Type: " << patient.blood_type << std::endl;
                std::cout << "Emergency Contact: " << patient.emergency_contact << std::endl;
            } else {
                std::cout << "Patient not found with ID: " << args[0] << std::endl;
            }
        } else {
            std::cout << "Error: Patient ID required" << std::endl;
        }
    }
    else if (command == "add_doctor") {
        if (args.size() >= 4) {
            Doctor doctor;
            doctor.id = generateID("DOC");
            doctor.name = args[0];
            doctor.specialty = args[1];
            doctor.contact = args[2];
            doctor.schedule = args[3];
            addDoctor(doctor);
        } else {
            std::cout << "Error: Insufficient arguments for add_doctor" << std::endl;
        }
    }
    else if (command == "list_doctors") {
        std::vector<Doctor> doctors = getAllDoctors();
        std::cout << "List of all doctors:" << std::endl;
        for (const auto& doctor : doctors) {
            std::cout << "ID: " << doctor.id << ", Name: " << doctor.name 
                      << ", Specialty: " << doctor.specialty << std::endl;
        }
    }
    else if (command == "book_appointment") {
        if (args.size() >= 4) {
            std::string patient_id = args[0];
            std::string doctor_id = args[1];
            std::string date = args[2];
            std::string time = args[3];
            
            if (isDoctorAvailable(doctor_id, date, time)) {
                Appointment appointment;
                appointment.id = generateID("APT");
                appointment.patient_id = patient_id;
                appointment.doctor_id = doctor_id;
                appointment.date = date;
                appointment.time = time;
                appointment.status = "Scheduled";
                addAppointment(appointment);
            } else {
                std::cout << "Error: Doctor is not available at the specified time" << std::endl;
            }
        } else {
            std::cout << "Error: Insufficient arguments for book_appointment" << std::endl;
        }
    }
    else if (command == "add_medical_record") {
        if (args.size() >= 6) {
            MedicalRecord record;
            record.id = generateID("MED");
            record.patient_id = args[0];
            record.doctor_id = args[1];
            record.date = args[2];
            record.diagnosis = args[3];
            record.treatment = args[4];
            record.notes = args[5];
            addMedicalRecord(record);
        } else {
            std::cout << "Error: Insufficient arguments for add_medical_record" << std::endl;
        }
    }
    else if (command == "get_medical_history") {
        if (args.size() >= 1) {
            std::string patient_id = args[0];
            std::vector<MedicalRecord> records = getMedicalRecordsByPatientId(patient_id);
            
            if (!records.empty()) {
                std::cout << "Medical History for Patient ID: " << patient_id << std::endl;
                for (const auto& record : records) {
                    std::cout << "Record ID: " << record.id << std::endl;
                    std::cout << "Date: " << record.date << std::endl;
                    std::cout << "Doctor ID: " << record.doctor_id << std::endl;
                    std::cout << "Diagnosis: " << record.diagnosis << std::endl;
                    std::cout << "Treatment: " << record.treatment << std::endl;
                    std::cout << "Notes: " << record.notes << std::endl;
                    std::cout << "------------------------" << std::endl;
                }
            } else {
                std::cout << "No medical records found for patient ID: " << patient_id << std::endl;
            }
        } else {
            std::cout << "Error: Patient ID required" << std::endl;
        }
    }
    else if (command == "generate_bill") {
        if (args.size() >= 5) {
            Bill bill;
            bill.id = generateID("BIL");
            bill.patient_id = args[0];
            bill.date = getCurrentDate();
            bill.consultation_fee = std::stod(args[1]);
            bill.medication_fee = std::stod(args[2]);
            bill.lab_fee = std::stod(args[3]);
            bill.other_charges = std::stod(args[4]);
            bill.total_amount = bill.consultation_fee + bill.medication_fee + bill.lab_fee + bill.other_charges;
            bill.payment_status = "Pending";
            addBill(bill);
            
            std::cout << "Bill Summary:" << std::endl;
            std::cout << "Bill ID: " << bill.id << std::endl;
            std::cout << "Patient ID: " << bill.patient_id << std::endl;
            std::cout << "Date: " << bill.date << std::endl;
            std::cout << "Consultation Fee: $" << bill.consultation_fee << std::endl;
            std::cout << "Medication Fee: $" << bill.medication_fee << std::endl;
            std::cout << "Lab Fee: $" << bill.lab_fee << std::endl;
            std::cout << "Other Charges: $" << bill.other_charges << std::endl;
            std::cout << "Total Amount: $" << bill.total_amount << std::endl;
            std::cout << "Payment Status: " << bill.payment_status << std::endl;
        } else {
            std::cout << "Error: Insufficient arguments for generate_bill" << std::endl;
        }
    }
    else if (command == "help") {
        std::cout << "Available commands:" << std::endl;
        std::cout << "add_patient <name> <age> <gender> <contact> <address> <blood_type> <emergency_contact>" << std::endl;
        std::cout << "list_patients" << std::endl;
        std::cout << "get_patient <patient_id>" << std::endl;
        std::cout << "add_doctor <name> <specialty> <contact> <schedule>" << std::endl;
        std::cout << "list_doctors" << std::endl;
        std::cout << "book_appointment <patient_id> <doctor_id> <date> <time>" << std::endl;
        std::cout << "add_medical_record <patient_id> <doctor_id> <date> <diagnosis> <treatment> <notes>" << std::endl;
        std::cout << "get_medical_history <patient_id>" << std::endl;
        std::cout << "generate_bill <patient_id> <consultation_fee> <medication_fee> <lab_fee> <other_charges>" << std::endl;
    }
    else {
        std::cout << "Unknown command: " << command << std::endl;
        std::cout << "Type 'help' for a list of available commands" << std::endl;
    }
}

int main() {
    // Initialize data files if they don't exist
    initializeFiles();
    
    std::cout << "=== Hospital Management System ===\n";
    std::cout << "Type 'help' for a list of commands\n";
    std::cout << "Type 'exit' to quit\n";
    
    std::string input;
    while (true) {
        std::cout << "> ";
        std::getline(std::cin, input);
        
        if (input == "exit") {
            break;
        }
        
        std::istringstream iss(input);
        std::string command;
        iss >> command;
        
        std::vector<std::string> args;
        std::string arg;
        while (iss >> std::quoted(arg)) {
            args.push_back(arg);
        }
        
        processCommand(command, args);
    }
    
    return 0;
} 