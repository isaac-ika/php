<?PHP
/*
    Nombre: f_subtipo_JS.inc
    Autor: Julio Tuozzo
    Función: Función para insertar las opciones de subtipo en <SELECT>
    Function: Function to insert the options of subtype in <SELECT>
    Ver: 2.00

*/


#### f_sub_tipo(select del formulario): inserta las opciones de "subtipo" en función del tipo ingresado.


echo
"    <SCRIPT LANGUAGE='JavaScript'>";


//Funcion que llena categoria de acuerdo a la seleccion de proceso

echo
"
    function llenar_categoria(elem)
        {
            var indice = 1;

            // Obtenemos el valor del elemento seleccionado
            var proceso_seleccionado = elem.options[elem.selectedIndex]. value;
            console.log(proceso_seleccionado);
            //apuntamos al catalogo que vamos a llenar
            var categoria_destino = document.ticket.categoria;
            console.log(categoria_destino);

         //Limpiamos los campos que pudieran existir en el catalogo
        ";
        //Cambios para limpiar tipo y subtipo al cambiar area
        //Víctor O. Santiago Sánchez
        //Yahuitl Tonatiúh Trejo Pérez
        echo "
        for (var i = document.ticket.tipo.options.length; i >= 0; i--){
            document.ticket.tipo.options[i] = null;
        } 

        for (var i = document.ticket.sub_tipo.options.length; i >= 0; i--){
            document.ticket.sub_tipo.options[i] = null;
        }   

        ";

        //Fin del cambio
        echo " 
        for (var i = document.ticket.categoria.options.length; i >= 0; i--)
            {
                document.ticket.categoria.options[i] = null; \n";
    
    //Hacemos el query
   $query="SELECT b.atributo, b.valor
            FROM {$MyPHD}atributo a, {$MyPHD}atributo b
            WHERE a.valor=b.atributo and a.atributo='$Process' and b.activo='S' and a.activo='S'
            ORDER BY b.atributo, b.valor";

    $result=mysql_query($query) or die (mysql_error());

    $atributo_ant="";
    while ($row = mysql_fetch_array($result))
        {
        if($atributo_ant!=$row['atributo'])
            {
                $atributo_ant=$row['atributo'];

             echo
             "}//Termino del for

             //Compara el campo seleccionado en Proceso y evalua 
             if(elem.options[elem.selectedIndex].value=='$atributo_ant')\n {";
            }

        if ($row['valor']==$categoria)
            {
                $selected='true';
            }
        else
            {
                $selected='false';
            }
        //Los nuevos campos para categoria    
        echo "\n CATEGORIA: categoria_destino.options[indice++] = new Option('{$row['valor']}');";

       }
echo
"   }

    }";


echo"

</SCRIPT> \n";








?>

