# posh (PochoOS Shell)

**posh** es una shell UNIX liviana escrita completamente en C desde cero, diseñada para formar parte del ecosistema del sistema operativo **PochoOS**.

## Características actuales
- Ciclo de vida REPL (Read-Evaluate-Print Loop).
- Ejecución de binarios del sistema mediante llamadas de sistema (`fork`, `execvp`, `waitpid`).
- Comandos integrados (*built-ins*): `cd`, `help`, `exit`.
- Prompt dinámico con información del directorio actual.

## Compilación y Ejecución

Para compilar e iniciar **posh**:

```bash
gcc main.c -o posh
./posh
