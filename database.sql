
CREATE DATABASE resqnet_db;

USE resqnet_db;

USE resqnet_db;

CREATE TABLE emergencies (
    request_id INT PRIMARY KEY,
    person_name VARCHAR(50) NOT NULL,
    emergency_type VARCHAR(50) NOT NULL,
    priority INT NOT NULL,
    status VARCHAR(20) DEFAULT 'Pending'
);

CREATE TABLE resources (
    resource_id INT PRIMARY KEY,
    resource_name VARCHAR(50) NOT NULL,
    available INT DEFAULT 1
);

CREATE TABLE emergency_reports (
    report_id INT AUTO_INCREMENT PRIMARY KEY,
    request_id INT,
    resource_id INT,
    person_name VARCHAR(50),
    emergency_type VARCHAR(50),
    priority INT,
    allocated_resource VARCHAR(50),
    processed_at TIMESTAMP DEFAULT CURRENT_TIMESTAMP
);

SHOW TABLES;

ALTER TABLE emergencies
ADD COLUMN created_at TIMESTAMP DEFAULT CURRENT_TIMESTAMP;
SELECT * FROM emergencies;
SELECT * FROM emergencies
WHERE request_id = 301;