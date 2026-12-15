	# Installation Guide

## 1. Introduction

This document provides instructions for installing, configuring and running the Student Information System (SIS).

The application uses Docker containers to provide an isolated and reproducible execution environment.

## 2. System Requirements

- Linux operating system (Ubuntu recommended).
- Docker Engine.
- Git.
- Bash.
- Internet connection for downloading Docker images and dependencies.
- Sufficient disk space for Docker images and database storage.

The project was developed and tested using Ubuntu 22.04.

## 3. Install Required Dependencies

Update the package repositories:

```bash
sudo apt update
```

Install Docker, Git and ShellCheck:

```bash
sudo apt install -y docker.io git shellcheck
```

Enable and start the Docker service:

```bash
sudo systemctl enable --now docker
```

Verify the installation:

```bash
docker --version
git --version
shellcheck --version
sudo docker info
```

C++, CMake and libpqxx dependencies are installed automatically inside the application container during the Docker build process.

## 4. Clone the Repository

```bash
git clone https://github.com/Metin312/System_prograc.git
cd System_prograc
```

During development, the latest implementation is available on the Developing branch:

```bash
git switch Developing
```

## 5. Configure Environment Variables

Create the environment configuration file:

```bash
cp .env.example .env
```

Open the configuration file:

```bash
nano .env
```

Example configuration:

```bash
POSTGRES_USER=sis_user
POSTGRES_PASSWORD='replace_with_secure_password'
POSTGRES_DB=sis_db
```

Replace the example password with a secure password before starting the application.

Protect the configuration file:

```bash
chmod 600 .env
```

The `.env` file contains sensitive database credentials and must not be committed to GitHub.

## 6. Configure Script Permissions

Ensure that all Bash scripts are executable:

```bash
chmod +x scripts/*.sh
```

## 7. Start the Application

Execute the startup script:

```bash
sudo ./scripts/start.sh
```

The startup script automatically performs the following operations:

1. Verifies Docker availability.
2. Loads environment variables.
3. Creates the Docker network if necessary.
4. Creates the persistent database volume if necessary.
5. Creates and starts the PostgreSQL container.
6. Waits for PostgreSQL readiness.
7. Builds the C++ application image.
8. Creates and executes the application container.

The first execution may take several minutes because Docker needs to download images and install dependencies.

When no application command is supplied, the application displays its available commands.

## 8. Verify Installation

Check the system status:

```bash
sudo ./scripts/status.sh
```

Verify the Docker containers:

```bash
sudo docker ps -a
```

Verify the Docker network:

```bash
sudo docker network inspect sis_network
```

Verify the persistent volume:

```bash
sudo docker volume inspect sis_data
```

Test database connectivity through the application:

```bash
sudo ./scripts/start.sh list
```

An empty student list is expected on a fresh installation.

## 9. Docker Resources

The following Docker resources are used by the application:

| Resource | Name |
