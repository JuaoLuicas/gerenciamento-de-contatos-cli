# ===============================================
# Variáveis de Configuração
# ===============================================

# O Compilador que será usado
CC = gcc

# Nome do arquivo executável final que será gerado
TARGET = gerenciador-contatos

# Arquivos fonte .c (você lista todos aqui)
SRCS = main.c ./src/funcoesContatos.c ./src/funcoesConsole.c

# Arquivos objeto .o (o makefile gera esta lista automaticamente)
OBJS = $(SRCS:.c=.o)

# Opções de compilação (flags):
# -Wall: Habilita todos os avisos (melhor prática)
# -g: Inclui informações de debug (útil se você usar um debugger como o GDB)
CFLAGS = -Wall -g

# ===============================================
# Regras de Compilação
# ===============================================

# 1. Regra Padrão (Target): Compila o executável final
# Depende de todos os arquivos objeto (.o)
$(TARGET): $(OBJS)
	@echo "Ligando todos os arquivos objeto..."
	$(CC) $(CFLAGS) $(OBJS) -o $(TARGET)
	@echo "Build do $(TARGET) concluído com sucesso!"

# 2. Regra para compilar um arquivo objeto (.o)
# Esta é uma regra implícita que diz como criar um .o a partir de um .c
%.o: %.c
	@echo "Compilando $<..."
	$(CC) $(CFLAGS) -c $< -o $@

# 3. Regra de Limpeza (clean): Remove arquivos gerados
# Usado para limpar o diretório e fazer um build do zero.
.PHONY: clean
clean:
	@echo "Limpando arquivos gerados (.o e executável)..."
	rm -f $(OBJS) $(TARGET)

.PHONY: run
run: $(TARGET)
	@echo "Executando $(TARGET)..."
	./$(TARGET)