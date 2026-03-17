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
    <div style={{ padding: 20 }}>
      <h1>C++ JSON Runner 🚀</h1>

      <h3>Input JSON</h3>
      <textarea
        rows={10}
        cols={60}
        value={input}
        onChange={(e) => setInput(e.target.value)}
      />

      <br /><br />

      <button onClick={runBackend} disabled={loading}>
        {loading ? "Running..." : "Run"}
      </button>

      <h3>Output</h3>
      <pre style={{ background: "#fffff", color: "#0f0", padding: 10 }}>
        {output}
      </pre>
    </div>
  );
}