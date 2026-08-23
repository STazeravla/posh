#include <sys/wait.h>
#include <unistd.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>

/*
  1. Declaraciones de prototipos de funciones
*/
void posh_loop(void);
char *posh_read_line(void);
char **posh_split_line(char *line);
int posh_launch(char **args);
int posh_execute(char **args);

int posh_cd(char **args);
int posh_help(char **args);
int posh_exit(char **args);

/*
  2. Lista de comandos integrados (Built-ins)
*/
char *builtin_str[] = {
  "cd",
  "help",
  "exit"
};

int (*builtin_func[]) (char **) = {
  &posh_cd,
  &posh_help,
  &posh_exit
};

int posh_num_builtins(void) {
  return sizeof(builtin_str) / sizeof(char *);
}

/*
  3. Implementación de Built-ins
*/
int posh_cd(char **args)
{
  if (args[1] == NULL) {
    fprintf(stderr, "posh: se esperaba un argumento para \"cd\"\n");
  } else {
    if (chdir(args[1]) != 0) {
      perror("posh");
    }
  }
  return 1;
}

int posh_help(char **args)
{
  int i;
  printf("PochoOS's posh (v0.1)\n");
  printf("Escribe el nombre de un programa y sus argumentos, luego presiona Enter.\n");
  printf("Comandos integrados disponibles:\n");

  for (i = 0; i < posh_num_builtins(); i++) {
    printf("  %s\n", builtin_str[i]);
  }

  printf("Usa el comando 'man' para obtener informacion sobre otros programas.\n");
  return 1;
}

int posh_exit(char **args)
{
  return 0;
}

/*
  4. Lógica de lectura y procesamiento
*/
char *posh_read_line(void)
{
  char *line = NULL;
  ssize_t bufsize = 0; 

  if (getline(&line, &bufsize, stdin) == -1){
    if (feof(stdin)) {
      exit(EXIT_SUCCESS);  // EOF (Ctrl+D)
    } else {
      perror("posh: error leyendo la linea");
      exit(EXIT_FAILURE);
    }
  }

  return line;
}

#define POSH_TOK_BUFSIZE 64
#define POSH_TOK_DELIM " \t\r\n\a"

char **posh_split_line(char *line)
{
  int bufsize = POSH_TOK_BUFSIZE, position = 0;
  char **tokens = malloc(bufsize * sizeof(char*));
  char *token;

  if (!tokens) {
    fprintf(stderr, "posh: error de asignacion de memoria\n");
    exit(EXIT_FAILURE);
  }

  token = strtok(line, POSH_TOK_DELIM);
  while (token != NULL) {
    tokens[position] = token;
    position++;

    if (position >= bufsize) {
      bufsize += POSH_TOK_BUFSIZE;
      tokens = realloc(tokens, bufsize * sizeof(char*));
      if (!tokens) {
        fprintf(stderr, "posh: error de reasignacion de memoria\n");
        exit(EXIT_FAILURE);
      }
    }

    token = strtok(NULL, POSH_TOK_DELIM);
  }
  tokens[position] = NULL;
  return tokens;
}

int posh_launch(char **args)
{
  pid_t pid;
  int status;

  pid = fork();
  if (pid == 0) {
    // Proceso Hijo
    if (execvp(args[0], args) == -1) {
      perror("posh");
    }
    exit(EXIT_FAILURE);
  } else if (pid < 0) {
    // Error al hacer fork
    perror("posh: error al crear proceso");
  } else {
    // Proceso Padre
    do {
      waitpid(pid, &status, WUNTRACED);
    } while (!WIFEXITED(status) && !WIFSIGNALED(status));
  }

  return 1;
}

int posh_execute(char **args)
{
  int i;

  if (args[0] == NULL) {
    // Comando vacio
    return 1;
  }

  for (i = 0; i < posh_num_builtins(); i++) {
    if (strcmp(args[0], builtin_str[i]) == 0) {
      return (*builtin_func[i])(args);
    }
  }

  return posh_launch(args);
}

void posh_loop(void){
  char *line;
  char **args;
  int status;

  do {
    // Ejemplo de prompt dinámico con color
    char cwd[1024];
    getcwd(cwd, sizeof(cwd));
    printf("\033[1;32mposh@PochoOS\033[0m:\033[1;34m%s\033[0m$ ", cwd);
    line = posh_read_line();
    args = posh_split_line(line);
    status = posh_execute(args);

    free(line);
    free(args);
  } while(status);
}

/*
  5. Punto de entrada principal
*/
int main(int argc, char **argv) {
  posh_loop();
  return EXIT_SUCCESS;
}
