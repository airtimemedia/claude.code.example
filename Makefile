.PHONY: help build run test stop clean logs shell

help: ## Show this help message
	@echo 'Usage: make [target]'
	@echo ''
	@echo 'Available targets:'
	@grep -E '^[a-zA-Z_-]+:.*?## .*$$' $(MAKEFILE_LIST) | sort | awk 'BEGIN {FS = ":.*?## "}; {printf "  %-15s %s\n", $$1, $$2}'

build: ## Build Docker image
	docker build -t hello-world-server:latest .

run: ## Run server in Docker container
	docker compose up -d hello-server

test: ## Run integration tests in Docker
	docker compose --profile test up test-runner

tunnel: ## Run server with Cloudflare Tunnel (public URL)
	docker compose --profile tunnel up hello-server-tunnel

tunnel-direct: ## Run server with tunnel using Docker directly
	docker run --rm -it hello-world-server:latest tunnel

stop: ## Stop all containers
	docker compose down

clean: ## Clean up containers and images
	docker compose down -v
	docker rmi hello-world-server:latest || true

logs: ## Show server logs
	docker compose logs -f hello-server

shell: ## Open shell in running container
	docker compose exec hello-server /bin/bash

build-local: ## Build project locally
	./build.sh

test-local: ## Run tests locally (requires running server)
	cd build && ./integration_tests