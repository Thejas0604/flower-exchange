# Flower Exchange - Full Stack Trading System

A high-performance flower trading platform with a C++ backend matching engine and a modern React/Next.js frontend.

---

## Overview

This project implements a complete order matching and reporting system for trading flower instruments. It consists of:

- **Backend:** C++ matching engine, exposed via a Node.js/Express API. Handles CSV order files, matches buy/sell orders, and returns execution reports.
- **Frontend:** Next.js/React web app for uploading order CSVs, running the engine, and viewing results in a user-friendly table.

---

## Architecture

```
[User Browser]
    │
    ▼
[Frontend (Next.js/React)]
    │   ▲
    ▼   │
[Backend (Node.js API)]
    │
    ▼
[C++ Matching Engine]
```

- The **frontend** lets users upload a CSV file of orders and displays both the input and output as formatted tables.
- The **backend** receives the CSV, runs the C++ engine, and returns the resulting execution report as CSV.
- The **C++ engine** performs all order validation, matching, and report generation.

---

## Quick Start

### 1. Backend
See [backend/README.md](backend/README.md) for full build and usage instructions.

- Build the C++ engine (Linux: `make`, Windows: `mingw32-make -f Makefile.win`).
- Start the Node.js API server (`node index.js`).

### 2. Frontend
See [frontend/README.md](frontend/README.md) for setup and usage.

- Install dependencies (`npm install`)
- Start the dev server (`npm run dev`)
- Open [http://localhost:3000](http://localhost:3000)

---

## Docker Compose Quick Start

You can run the entire stack (backend and frontend) with Docker Compose:

1. Build and start all services:
   ```bash
   docker-compose up --build
   ```
2. Open your browser at [http://localhost:3000](http://localhost:3000) to use the frontend UI.

- The backend will be available at http://localhost:5000
- The frontend will hot-reload on code changes (mounted as a volume)

See the root `docker-compose.yml`, `Dockerfile.backend`, and `Dockerfile.frontend` for details.

---

## CSV File Format

- **Input:**
  - See [backend/README.md](backend/README.md#input-format) for required columns and validation rules.
- **Output:**
  - See [backend/README.md](backend/README.md#output-format) for execution report structure.

---

## Project Structure

```
flower-exchange/
├── backend/    # C++ engine, Node.js API, build scripts, test data
├── frontend/   # Next.js/React web UI
└── README.md   # Central project overview (this file)
```

- See each subfolder's README for details.

---

## Troubleshooting
- Backend must be running and accessible at `http://localhost:5000` for the frontend to work.
- CORS is enabled by default in the backend.
- For CSV format and error details, see backend/README.md.
