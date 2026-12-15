#ifndef INFRAESTRUCTURA_H
#define INFRAESTRUCTURA_H

#define INFRA_TODO_OK             0
#define INFRA_ERROR_APERTURA      1
#define INFRA_ERROR_GENERACION    2
#define INFRA_ERROR_LECTURA       3
#define INFRA_ERROR_ARBOL         4

int infra_crearArchivoProductos(const char *rutaProductos);
int infra_crearArchivoPedidos(const char *rutaPedidos);
int infra_generarIndice(const char *rutaProductos, const char *rutaIdx);

int infra_listarProductos(const char *ruta);
int infra_listarPedidos(const char *ruta);
int infra_listarIndice(const char *ruta);
int infra_listarPedidosRealizados(const char *ruta);
int infra_listarPedidosFaltantes(const char *ruta);

#endif