#include <fecha.h>

int fecha_comparar(Fecha uno, Fecha dos)
{
    if ( uno.anio != dos.anio )
        return ( uno.anio > dos.anio ) - ( uno.anio < dos.anio );
    if ( uno.mes != dos.mes )
        return ( uno.mes > dos.mes ) - ( uno.mes < dos.mes );
    return ( uno.dia > dos.dia ) - ( uno.dia < dos.dia );
}

int fecha_esValidaMinimal(Fecha estudiada)
{
    return  estudiada.dia >= 1 &&
            estudiada.dia <= 31 &&
            estudiada.mes >= 1 &&
            estudiada.mes <= 12;
}

int fecha_esAnterior(Fecha f, Fecha limiteSuperior)
{
    if ( f.anio < limiteSuperior.anio ) return 1;
    else if ( f.anio > limiteSuperior.anio ) return 0;
    else if ( f.mes < limiteSuperior.mes ) return 1;
    else if ( f.mes > limiteSuperior.mes ) return 0;
    else if ( f.dia < limiteSuperior.dia ) return 1;
    return 0;
}