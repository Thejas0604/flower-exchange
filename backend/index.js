const express = require("express");
const { spawn } = require("child_process");
const path = require("path"); 
const cors = require("cors");

const app = express();
app.use(express.json());
app.use(cors());

const traderPath = path.join(__dirname, "trader");

app.post("/run", (req, res) => {
    const inputJson = req.body;
    console.log("Working");

    const process = spawn(traderPath);

    let output = "";
    let error = "";

    // Send JSON to C++
    process.stdin.write(JSON.stringify(inputJson));
    process.stdin.end();

    // Capture output
    process.stdout.on("data", (data) => {
        output += data.toString();
    });

    process.stderr.on("data", (data) => {
        error += data.toString();
    });

    process.on("close", (code) => {
        if (code !== 0) {
            return res.status(500).json({ error });
        }

        try {
            const parsed = JSON.parse(output);
            res.json(parsed);
        } catch (e) {
            res.status(500).json({
                error: "Invalid JSON from C++",
                raw: output
            });
        }
    });
});

app.listen(5000, () => {
    console.log("Server running on http://localhost:5000");
});