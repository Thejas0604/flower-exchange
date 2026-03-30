
const express = require("express");
const { spawn } = require("child_process");
const path = require("path");
const cors = require("cors");
const multer = require("multer");
const fs = require("fs");

const app = express();
app.use(cors());

const storage = multer.diskStorage({
    destination: function (req, file, cb) {
        cb(null, path.join(__dirname, "uploads/"));
    },
    filename: function (req, file, cb) {
        cb(null, Date.now() + path.extname(file.originalname));
    }
});

const upload = multer({ storage: storage });
const traderPath = path.join(__dirname, "trader.exe");

// POST /run expects a CSV file upload with field name 'orders'
app.post("/run", upload.single("orders"), (req, res) => {
    if (!req.file) {
        return res.status(400).json({ error: "No CSV file uploaded. Use field name 'orders'." });
    }

    const inputFile = req.file.path;
    const outputFile = path.join(__dirname, "uploads", `execution_rep_${Date.now()}.csv`);

    const process = spawn(traderPath, [inputFile, outputFile]);

    let error = "";

    process.stderr.on("data", (data) => {
        error += data.toString();
    });

    process.on("close", (code) => {
        if (code !== 0) {
            // Clean up files
            fs.unlink(inputFile, () => {});
            fs.unlink(outputFile, () => {});
            return res.status(500).json({ error });
        }

        fs.readFile(outputFile, "utf8", (err, data) => {
            // Clean up files
            fs.unlink(inputFile, () => {});
            fs.unlink(outputFile, () => {});
            if (err) {
                return res.status(500).json({ error: "Failed to read output CSV." });
            }
            res.type("text/csv").send(data);
        });
    });
});

app.listen(5000, () => {
    console.log("Server running on http://localhost:5000");
});