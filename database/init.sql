-- Student Information System
-- PostgreSQL Database Schema

CREATE TABLE IF NOT EXISTS students (
    id INTEGER PRIMARY KEY CHECK (id > 0),
    name VARCHAR(100) NOT NULL,
    surname VARCHAR(100) NOT NULL,
    department VARCHAR(100) NOT NULL,
    email VARCHAR(255) NOT NULL
);
