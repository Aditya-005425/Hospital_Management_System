# Hospital Management System

A modular, full-stack simulation project for managing hospitals and medical facilities. This project uses a C++ backend for file-based data storage and operations, connected to an HTML/CSS/JavaScript frontend.

## Project Structure

- `index.html`: Dashboard with links to all modules
- `registration.html`: Patient registration form
- `doctor.html`: Doctor admin panel
- `appointment.html`: Appointment booking page
- `history.html`: Medical history display
- `billing.html`: Billing and cost calculation
- `styles.css`: Centralized styling (responsive)
- `script.js`: Shared JS (DOM updates, validation)
- `backend.cpp`: Simulated backend logic using file I/O
- Data files:
  - `patients.txt`: Storage for patient data
  - `doctors.txt`: Storage for doctor data
  - `appointments.txt`: Appointment logs
  - `medical_history.txt`: Past patient visits
  - `bills.txt`: Billing records

## Setup Instructions

### Compiling the Backend

1. Compile the C++ backend using:
   ```
   g++ -o hospital_backend backend.cpp
   ```

2. Run the compiled backend:
   ```
   ./hospital_backend
   ```
   
   On Windows:
   ```
   hospital_backend.exe
   ```

### Using the System

1. Open `index.html` in your web browser to access the dashboard
2. Navigate to different modules using the provided links
3. When submitting forms, data will be saved to text files via the backend
4. The frontend will display confirmations after successful operations

### Manual Backend-Frontend Connection

This project simulates a real server by:
1. Frontend collects data through forms
2. Data is temporarily stored in localStorage when needed
3. Backend processes are triggered manually by running the compiled program
4. Backend reads/writes to text files for persistent storage
5. Frontend displays data by reading from the text files

## Project Modules

- **Patient Registration**: Add new patients to the system
- **Doctor Management**: Add/edit doctor details and view available doctors
- **Appointment Booking**: Schedule appointments with available doctors
- **Medical History Viewer**: View patient visit history
- **Billing System**: Calculate and generate invoices

## Note

This is a simulation project. In a real-world scenario, you would use actual server technologies and databases rather than file I/O for data persistence. 