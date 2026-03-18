BUILD_DIR := build

.PHONY: build clean run help

help:
	@echo "Comandos disponíveis:"
	@echo "  make build  - Compila o projeto"
	@echo "  make run    - Compila e executa"
	@echo "  make clean  - Remove arquivos de build"

build:
	@mkdir -p $(BUILD_DIR)
	@cd $(BUILD_DIR) && cmake .. && make

run: build
	@./$(BUILD_DIR)/solver

clean:
	@rm -rf $(BUILD_DIR)
