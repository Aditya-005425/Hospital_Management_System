/**
 * Hospital Management System
 * Shared JavaScript functionality
 */

// Initialize localStorage if not already initialized
if (!localStorage.getItem('hms_initialized')) {
    initializeLocalStorage();
}

// Set the "last backend run" time when the page loads
// This is a simulation since we can't actually detect when the backend runs
document.addEventListener('DOMContentLoaded', function() {
    // Check if this is the first time loading any page in this session
    if (!sessionStorage.getItem('session_initialized')) {
        // Set the backend last run time to simulate the backend being active
        const lastRunTime = new Date();
        localStorage.setItem('backend_last_run', lastRunTime.toISOString());
        localStorage.setItem('data_files_initialized', 'true');
        sessionStorage.setItem('session_initialized', 'true');
    }
});

/**
 * Initialize localStorage with empty arrays for all data types
 */
function initializeLocalStorage() {
    localStorage.setItem('hms_initialized', 'true');
    localStorage.setItem('patients', JSON.stringify([]));
    localStorage.setItem('doctors', JSON.stringify([]));
    localStorage.setItem('appointments', JSON.stringify([]));
    localStorage.setItem('medicalRecords', JSON.stringify([]));
    localStorage.setItem('bills', JSON.stringify([]));
    localStorage.setItem('last_activity', 'System initialized: ' + new Date().toLocaleString());
}

/**
 * Format a date string to a more readable format
 * @param {string} dateString - ISO date string
 * @returns {string} Formatted date
 */
function formatDate(dateString) {
    const options = { year: 'numeric', month: 'long', day: 'numeric' };
    return new Date(dateString).toLocaleDateString(undefined, options);
}

/**
 * Format currency
 * @param {number} amount - The amount to format
 * @returns {string} Formatted currency string
 */
function formatCurrency(amount) {
    return '$' + amount.toFixed(2);
}

/**
 * Generate a unique ID with prefix
 * @param {string} prefix - Prefix for the ID (e.g., PAT, DOC)
 * @returns {string} Unique ID
 */
function generateId(prefix) {
    return prefix + Date.now();
}

/**
 * Show notification
 * @param {string} message - Notification message
 * @param {string} type - Notification type (success, error, info)
 */
function showNotification(message, type = 'info') {
    // Check if notification elements exist on this page
    const notification = document.getElementById('notification');
    const messageElement = document.getElementById('notification-message');
    
    if (!notification || !messageElement) return;
    
    notification.className = 'notification';
    notification.classList.add(type);
    messageElement.textContent = message;
    
    notification.style.display = 'flex';
    
    // Auto hide after 5 seconds
    setTimeout(() => {
        notification.style.display = 'none';
    }, 5000);
}

/**
 * Validate form data
 * @param {object} data - Form data
 * @param {array} requiredFields - Array of required field names
 * @returns {boolean} Whether the form is valid
 */
function validateForm(data, requiredFields) {
    for (const field of requiredFields) {
        if (!data[field]) {
            showNotification(`Field "${field}" is required`, 'error');
            return false;
        }
    }
    return true;
}

/**
 * Sync data with localStorage
 * This simulates syncing with the backend
 * @param {string} entity - Entity type (patients, doctors, etc.)
 * @param {array} data - Data to sync
 */
function syncWithLocalStorage(entity, data) {
    localStorage.setItem(entity, JSON.stringify(data));
    localStorage.setItem('last_activity', `${entity} data updated: ` + new Date().toLocaleString());
}

/**
 * Check if a doctor is available at a specific date and time
 * @param {string} doctorId - Doctor ID
 * @param {string} date - Appointment date
 * @param {string} time - Appointment time
 * @returns {boolean} Whether the doctor is available
 */
function isDoctorAvailable(doctorId, date, time) {
    const appointments = JSON.parse(localStorage.getItem('appointments') || '[]');
    
    // Check if there's already an appointment with this doctor at the same time
    const conflicting = appointments.find(appointment => 
        appointment.doctorId === doctorId && 
        appointment.date === date && 
        appointment.time === time &&
        appointment.status !== 'Cancelled'
    );
    
    return !conflicting;
}

/**
 * Get doctor's schedule
 * @param {string} doctorId - Doctor ID
 * @returns {string} Doctor's schedule
 */
function getDoctorSchedule(doctorId) {
    const doctors = JSON.parse(localStorage.getItem('doctors') || '[]');
    const doctor = doctors.find(doc => doc.id === doctorId);
    return doctor ? doctor.schedule : '';
}

/**
 * Get patient details
 * @param {string} patientId - Patient ID
 * @returns {object|null} Patient object or null if not found
 */
function getPatientDetails(patientId) {
    const patients = JSON.parse(localStorage.getItem('patients') || '[]');
    return patients.find(patient => patient.id === patientId) || null;
}

/**
 * Get doctor details
 * @param {string} doctorId - Doctor ID
 * @returns {object|null} Doctor object or null if not found
 */
function getDoctorDetails(doctorId) {
    const doctors = JSON.parse(localStorage.getItem('doctors') || '[]');
    return doctors.find(doctor => doctor.id === doctorId) || null;
}

/**
 * Check if a value is a valid date string
 * @param {string} dateString - The date string to validate
 * @returns {boolean} Whether the date is valid
 */
function isValidDate(dateString) {
    const date = new Date(dateString);
    return !isNaN(date.getTime());
}

/**
 * Check if a value is a valid number
 * @param {any} value - The value to check
 * @returns {boolean} Whether the value is a valid number
 */
function isValidNumber(value) {
    return !isNaN(parseFloat(value)) && isFinite(value);
} 