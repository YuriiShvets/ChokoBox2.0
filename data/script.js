const logList = document.getElementById("logList");
let autoScrollEnabled = true;

document.getElementById("giveChocolateBtn").addEventListener("click", async () => {
    try {
        const response = await fetch("/api/give_the_chocolate", {
            method: "POST"
        });

        if (response.ok) {
            const text = await response.text();
            console.log("Giving the chokolate... ", text);
        } else {
            console.error("Server error:", response.status);
        }
        loadLogs();
        logList.scrollTop = logList.scrollHeight;
    } catch (error) {
        console.error("Error:", error);
    }
});

// Detect when the user scrolls manually
logList.addEventListener("scroll", () => {
    // Check if the user is within 10px of the bottom
    const isAtBottom = logList.scrollHeight - logList.scrollTop - logList.clientHeight <= 10;
    autoScrollEnabled = isAtBottom;
});

async function loadLogs() {

    try {
        // Fetch the JSON array from the ESP8266
        const response = await fetch('/api/logs');
        const items = await response.json();

        // Clear existing list items
        logList.innerHTML = '';

        // Create and append a new <li> for each element
        items.forEach(item => {
            const li = document.createElement('li');
            li.textContent = item;
            logList.appendChild(li);
        });
    } catch (error) {
        logList.innerHTML = '<li>Error loading items from ESP8266</li>';
        console.error('Fetch error:', error);
    }
}

// Automatically scroll to the bottom whenever #logList changes and autoscroll is enabled
const observer = new MutationObserver(() => {
    if (autoScrollEnabled) {
        logList.scrollTop = logList.scrollHeight;
    }
});

observer.observe(logList, { childList: true });


const UPDATE_INTERVAL_MS = 2000; // Poll every 2 seconds

// Start periodic updates
setInterval(() => {
    loadLogs();
}, UPDATE_INTERVAL_MS);

// Automatically load the list when the page opens
window.onload = loadLogs;