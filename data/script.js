
async function loadLogs() {
    const listElement = document.getElementById('logList');

    try {
        // Fetch the JSON array from the ESP8266
        const response = await fetch('/api/logs');
        const items = await response.json();

        // Clear existing list items
        listElement.innerHTML = '';

        // Create and append a new <li> for each element
        items.forEach(item => {
            const li = document.createElement('li');
            li.textContent = item;
            listElement.appendChild(li);
        });
    } catch (error) {
        listElement.innerHTML = '<li>Error loading items from ESP8266</li>';
        console.error('Fetch error:', error);
    }
}

const UPDATE_INTERVAL_MS = 2000; // Poll every 2 seconds

// Start periodic updates
setInterval(() => {
    loadLogs();
}, UPDATE_INTERVAL_MS);

// Automatically load the list when the page opens
window.onload = loadLogs;