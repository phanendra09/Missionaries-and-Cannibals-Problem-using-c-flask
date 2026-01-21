function render(state) {
    let left = "";
    let right = "";

    // M = Missionaries (🧑‍🤝‍🧑), C = Cannibals (👹)
    for (let i = 0; i < state.M; i++) left += "🧑";
    for (let i = 0; i < state.C; i++) left += "👹";

    for (let i = 0; i < 3 - state.M; i++) right += "🧑";
    for (let i = 0; i < 3 - state.C; i++) right += "👹";

    document.getElementById("left").innerText = left;
    document.getElementById("right").innerText = right;

    let boat = document.getElementById("boat");
    
    // Move boat: 0 = Left, 1 = Right
    // We translate 250px because the river is 600px wide and banks take space
    boat.style.transform = state.B === 0 ? "translateX(0px)" : "translateX(250px)";
}

function start() {
    fetch("http://127.0.0.1:5000/solve")
        .then(r => r.json())
        .then(data => {
            if(data.error) {
                alert("Error: " + data.error);
                return;
            }
            
            let path = data;
            let i = 0;
            
            // Render initial state
            render(path[0]);

            // Animate steps
            let interval = setInterval(() => {
                i++;
                if (i >= path.length) { 
                    clearInterval(interval); 
                    return; 
                }
                render(path[i]);
            }, 1200); // 1.2 seconds per step for smoother viewing
        })
        .catch(err => alert("Failed to connect to API. Is python api.py running?"));
}