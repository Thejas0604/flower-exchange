"use client";

import { useState } from "react";

export default function Home() {
    const [file, setFile] = useState<File | null>(null);
    const [inputTableData, setInputTableData] = useState<string[][]>([]);
    const [outputTableData, setOutputTableData] = useState<string[][]>([]);
    const [loading, setLoading] = useState(false);

    const parseCSV = (csvText: string) => {
        const rows = csvText.trim().split("\n");
        return rows.map((row) => row.split(","));
    };

    // Read input CSV locally when file selected
    const handleFileChange = (selectedFile: File) => {
        setFile(selectedFile);

        const reader = new FileReader();
        reader.onload = (e) => {
            const text = e.target?.result as string;
            const parsed = parseCSV(text);
            setInputTableData(parsed);
        };
        reader.readAsText(selectedFile);
    };

    const runBackend = async () => {
        if (!file) return alert("Please select a CSV file");

        setLoading(true);
        setOutputTableData([]);

        const formData = new FormData();
        formData.append("orders", file);

        try {
            const res = await fetch("http://localhost:5000/run", {
                method: "POST",
                body: formData,
            });

            const text = await res.text();
            const parsed = parseCSV(text);
            setOutputTableData(parsed);
        } catch {
            alert("Error running backend");
        }

        setLoading(false);
    };

    const renderTable = (data: string[][]) => (
        <div style={styles.tableContainer}>
            <table style={styles.table}>
                <thead>
                    <tr>
                        {data[0].map((header, i) => (
                            <th key={i} style={styles.th}>
                                {header}
                            </th>
                        ))}
                    </tr>
                </thead>
                <tbody>
                    {data.slice(1).map((row, i) => (
                        <tr
                            key={i}
                            style={{
                                background:
                                    i % 2 === 0 ? "#ffffff" : "#f8fafc",
                            }}
                        >
                            {row.map((cell, j) => (
                                <td key={j} style={styles.td}>
                                    {cell}
                                </td>
                            ))}
                        </tr>
                    ))}
                </tbody>
            </table>
        </div>
    );

    return (
        <div style={styles.page}>
            <div style={styles.container}>
                <h1 style={styles.title}>Flower Exchange</h1>
                <p style={styles.subtitle}>Order Matching Engine</p>

                {/* Upload */}
                <div style={styles.uploadWrapper}>
                    <input
                        type="file"
                        accept=".csv"
                        onChange={(e) => {
                            if (e.target.files && e.target.files[0]) {
                                handleFileChange(e.target.files[0]);
                            }
                        }}
                        style={styles.fileInput}
                    />
                    <div style={styles.uploadBox}>
                        {file ? file.name : "Click or Drag CSV file here"}
                    </div>
                </div>

                {/* Input CSV Table */}
                {inputTableData.length > 0 && (
                    <>
                        <h3 style={styles.sectionTitle}>Input Orders</h3>
                        {renderTable(inputTableData)}
                    </>
                )}

                <button onClick={runBackend} style={styles.button}>
                    {loading ? "Running..." : "Run Orders"}
                </button>

                {/* Output CSV Table */}
                {outputTableData.length > 0 && (
                    <>
                        <h3 style={styles.sectionTitle}>Execution Report</h3>
                        {renderTable(outputTableData)}
                    </>
                )}
            </div>
        </div>
    );
}

const styles: any = {
    page: {
        minHeight: "100vh",
        display: "flex",
        justifyContent: "center",
        alignItems: "center",
        background: "#f8fafc",
        fontFamily: "Inter, Arial, sans-serif",
    },
    container: {
        width: 900,
        background: "#ffffff",
        padding: 40,
        borderRadius: 8,
        border: "1px solid #e2e8f0",
    },
    title: {
        fontSize: 28,
        fontWeight: 600,
        marginBottom: 4,
        color: "#0f172a",
    },
    subtitle: {
        fontSize: 14,
        color: "#64748b",
        marginBottom: 30,
    },
    sectionTitle: {
        marginTop: 20,
        marginBottom: 10,
        color: "#0f172a",
    },
    button: {
        width: "100%",
        padding: "10px",
        borderRadius: 6,
        border: "1px solid #0f172a",
        background: "#0f172a",
        color: "white",
        fontSize: 14,
        cursor: "pointer",
        marginTop: 20,
        marginBottom: 20,
    },

    tableContainer: {
        overflowX: "auto",
        border: "1px solid #e2e8f0",
        borderRadius: 8,
        marginBottom: 20,
    },
    table: {
        width: "100%",
        borderCollapse: "collapse",
    },
    th: {
        textAlign: "left",
        padding: "12px",
        background: "#f1f5f9",
        color: "#334155",
        fontWeight: 600,
        fontSize: 13,
        borderBottom: "1px solid #e2e8f0",
    },
    td: {
        padding: "12px",
        fontSize: 13,
        color: "#0f172a",
        borderBottom: "1px solid #f1f5f9",
    },
    uploadWrapper: {
        position: "relative",
        marginBottom: 20,
    },
    fileInput: {
        position: "absolute",
        width: "100%",
        height: "100%",
        opacity: 0,
        cursor: "pointer",
        zIndex: 2,
    },
    uploadBox: {
        border: "2px dashed #e2e8f0",
        borderRadius: 8,
        padding: 30,
        textAlign: "center",
        color: "#64748b",
        background: "#f8fafc",
        fontSize: 14,
    },
};