#ifndef XMLVERIF_H_INCLUDED
#define XMLVERIF_H_INCLUDED

#include <stdio.h>

#define XML_EXITO           0
#define XML_ERR_MEM         1
#define XML_ERR_ARCH        2
#define XML_ERR_ARGS        3

#define XML_TAG_MAX                 128
#define XML_TAG_APERTURA            "<"
#define XML_TAG_CERRADURA           ">"
#define XML_TAG_INICIO_CERRADURA    "</"

#define XML_VERS_CONST      "<?xml version="

typedef char* Xml;
typedef char XmlTag[XML_TAG_MAX];

int xml_obtenerDesdeArchivo(Xml* destino, FILE* fuente);

void xml_mostrar(const Xml* xml);

int xml_esValido(Xml* xml);

void xml_destruir(Xml* destruido);

#endif // XMLVERIF_H_INCLUDED
