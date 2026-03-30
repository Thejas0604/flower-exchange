
# Flower Exchange - Frontend

A simple web interface for uploading order CSV files to the Flower Exchange backend, running the C++ matching engine, and viewing the resulting execution report.

## Features
- Upload a CSV file containing orders (see backend for format)
- Sends the file to the backend via HTTP POST
- Displays the resulting execution report CSV in the browser
- Modern, minimal UI built with Next.js and React

## Folder Structure

```
frontend/
├── app/                # Main Next.js app directory
│   ├── layout.tsx      # App layout
│   ├── page.tsx        # Main page (CSV upload UI)
│   └── globals.css     # Global styles
├── public/             # Static assets
├── package.json        # Project dependencies and scripts
├── tsconfig.json       # TypeScript configuration
└── ...                 # Other config files
```

## Prerequisites
- Node.js (v18 or later recommended)
- npm or yarn
- The backend server must be running (see backend/README.md)

## Setup & Run

1. Install dependencies:
	```bash
	cd frontend
	npm install
	# or
	yarn install
	```

2. Start the development server:
	```bash
	npm run dev
	# or
	yarn dev
	```

3. Open your browser and go to [http://localhost:3000](http://localhost:3000)

4. Upload a CSV file (see backend/README.md for format), click Run, and view the output CSV.

## How it Works
- The frontend provides a file input for uploading a CSV file.
- On clicking Run, the file is sent as form-data to the backend endpoint (`/run`).
- The backend processes the file using the C++ matching engine and returns the execution report as CSV.
- The frontend displays the output CSV in a styled code block.

## CSV Format
Refer to the [backend/README.md](../backend/README.md) for details on the required CSV input format and the structure of the output execution report.

## Troubleshooting
- Ensure the backend is running and accessible at `http://localhost:5000`.
- CORS errors? The backend must have CORS enabled (it is, by default).
- File not uploading? Make sure you select a `.csv` file and the backend is reachable.
