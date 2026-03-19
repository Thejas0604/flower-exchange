"use client";

import { useState } from "react";

export default function Home() {
  const [input, setInput] = useState('{\n  "name": "Thejas"\n}');
  const [output, setOutput] = useState("");
  const [loading, setLoading] = useState(false);

  const runBackend = async () => {
    setLoading(true);
    setOutput("");

    try {
      const res = await fetch("http://localhost:5000/run", {
        method: "POST",
        headers: {
          "Content-Type": "application/json",
        },
        body: input,
      });

      const data = await res.json();
      setOutput(JSON.stringify(data, null, 2));
      } catch (err) {
        if (err instanceof Error) {
          setOutput("Error: " + err.message);
          console.error(err.message);
        } else {
          setOutput("Unknown error: " + String(err));
          console.error('Unknown error', err);
        }
      }

    setLoading(false);
  };

  return (
    <div style={{ minHeight: "100vh", display: "flex", justifyContent: "center", alignItems: "center", background: "#f5f7fa" }}>
      <div style={{ background: "#fff", borderRadius: 16, boxShadow: "0 4px 24px rgba(0,0,0,0.12)", padding: 32, maxWidth: 600, width: "100%" }}>
        <h1 style={{ textAlign: "center", color: "#2d3748", marginBottom: 24 }}>C++ JSON Runner 🚀</h1>

        <label htmlFor="input-json" style={{ fontWeight: 600, color: "#4a5568", fontSize: 18 }}>Input JSON</label>
        <textarea
          id="input-json"
          rows={8}
          style={{
            width: "100%",
            marginTop: 8,
            marginBottom: 24,
            borderRadius: 8,
            border: "1px solid #cbd5e1",
            padding: 12,
            fontSize: 16,
            fontFamily: "monospace",
            background: "#f9fafb",
            color: "#2d3748",
            outline: "none",
            boxShadow: "0 1px 2px rgba(0,0,0,0.03)"
          }}
          value={input}
          onChange={(e) => setInput(e.target.value)}
        />

        <button
          onClick={runBackend}
          disabled={loading}
          style={{
            width: "100%",
            padding: "12px 0",
            borderRadius: 8,
            border: "none",
            background: loading ? "#a0aec0" : "#3182ce",
            color: "#fff",
            fontWeight: 700,
            fontSize: 18,
            cursor: loading ? "not-allowed" : "pointer",
            marginBottom: 24,
            transition: "background 0.2s"
          }}
        >
          {loading ? "Running..." : "Run"}
        </button>

        <label htmlFor="output-json" style={{ fontWeight: 600, color: "#4a5568", fontSize: 18 }}>Output</label>
        <pre
          id="output-json"
          style={{
            background: "#1a202c",
            color: "#f6e05e",
            borderRadius: 8,
            padding: 16,
            fontSize: 15,
            fontFamily: "monospace",
            minHeight: 120,
            marginTop: 8,
            whiteSpace: "pre-wrap",
            wordBreak: "break-word"
          }}
        >
          {output}
        </pre>
      </div>
    </div>
  );
}