<?PHP
/*
    Nombre: atr_insert.inc
    Autor: Julio Tuozzo
    Función: Inserta el atributo en la tabla
    Function: Inserts the attribute in the table
    Ver: 2.00
*/

## Formateo los datos para insertarlos
// Formating the data before insert.

  $atributo=trim(strip_tags($_POST['atributo']));
  $valor=trim(strip_tags($_POST['valor']));
  $valor_atributo=trim(strip_tags($_POST['valor_atributo']));
  $valor_subarea=trim(strip_tags($_POST['valor_subarea']));
  $valor_tipo=trim(strip_tags($_POST['valor_tipo']));
  $user=$_SESSION['PHD_OPERADOR'];
  $proceso=trim(strip_tags($_POST['proceso']));
  $categoria=trim(strip_tags($_POST['categoria']));
  $tipo=trim(strip_tags($_POST['tipo']));
  $sub_tipo=trim(strip_tags($_POST['sub_tipo']));
## Inicializo la variable para que quede seleccionada la clase de atributo en el<SELECT>
// Inicialicing the variables that make "selected" the <SELECT> attribute

switch ($atributo)
    {
        case $Contact:
         $opt_contact="selected";
         break;

         case $State:
         $opt_state="selected";
         break;

         case $Process:
         $opt_process="selected";
         break;

         case $Category:
         $opt_category="selected";
         break;

         case $Type:
         $opt_type="selected";
         break;

         case $Sub_type:
         $opt_sub_type="selected";
         break;


    }

    if($proceso && $valor_atributo != ''){
        $query="INSERT INTO {$MyPHD}atributo VALUES
                (NULL,
                '$proceso',
                       '$valor_atributo',
                       'S',
                       '$user',
                       NOW(),
                       '$user',
                       NOW())";
            
            $insert=mysql_query($query) or die (mysql_error());
            // Blanqueo variables
            $mensaje=str_replace("%1%", "$atributo - $valor ",$Was_loaded );
            $valor='';
            echo "<SCRIPT>alert('La subarea ha sido agregada');</SCRIPT>";
    }

if($categoria && $valor_subarea != ''){
        $query="INSERT INTO {$MyPHD}atributo VALUES
                (NULL,
                '$categoria',
                       '$valor_subarea',
                       'S',
                       '$user',
                       NOW(),
                       '$user',
                       NOW())";
            $insert=mysql_query($query) or die (mysql_error());
            // Blanqueo variables
            $mensaje=str_replace("%1%", "$atributo - $valor ",$Was_loaded );
            $valor='';
            echo "<SCRIPT>alert('El tipo ha sido agregado');</SCRIPT>";
    }

if($tipo && $valor_tipo != ''){
        $query="INSERT INTO {$MyPHD}atributo VALUES
                (NULL,
                '$tipo',
                       '$valor_tipo',
                       'S',
                       '$user',
                       NOW(),
                       '$user',
                       NOW())";
            $insert=mysql_query($query) or die (mysql_error());
            // Blanqueo variables
            $mensaje=str_replace("%1%", "$atributo - $valor ",$Was_loaded );
            $valor='';

            echo "<SCRIPT>alert('El subtipo ha sido agregado');</SCRIPT>";
    }

/*if($sub_tipo && strlen($valor_sub_tipo) > 0){
        $query="INSERT INTO {$MyPHD}atributo VALUES
                (NULL,
                '$sub_tipo',
                       '$valor_sub_tipo',
                       'S',
                       '$user',
                       NOW(),
                       '$user'
                       NOW())";
                echo "Mando el nuevo subtipo: ".$query;
            $insert=mysql_query($query) or die (mysql_error());
            // Blanqueo variables
            $mensaje=str_replace("%1%", "$atributo - $valor ",$Was_loaded );
            $valor='';
    }*/

## Valido datos antes de darlos de alta
// Valid the data before insert


   /*if (strlen($valor)<1)
    	{$mensaje=$Blank_value;
        }*/
   elseif (!preg_match('#^[-a-zA-Z0-9" "]+$#', $valor))
     	{$mensaje="$valor $Invalid_character";
        }
   else
   
        {## Verifico que no exista
         // Check that not exists
   
        $query="SELECT * FROM {$MyPHD}atributo WHERE atributo='$atributo' AND valor='$valor'";
        $result=mysql_query($query) or die (mysql_error());
   
        if (mysql_num_rows($result)>0)
                {$mensaje="$Attribute_exists_1 '$atributo' $Attribute_exists_2 '$valor' $Attribute_exists_3";
                }
        else

            ##  Lo doy de alta en la base
            {## Armo el query y lo ejecuto
                //insert into Bd_hd.atributo (atributo, valor, activo,insert_oper,insert_datetime,update_oper,update_datetime) values('Cámaras y Sensores','MUAV','S','MA',now(),'MA',now());

             $query="INSERT INTO {$MyPHD}atributo VALUES
                (NULL,'$atributo',
					   '$valor',
					   'S',
					   '$user',
					   NOW(),
					   '$user',
					   NOW())";
            $insert=mysql_query($query) or die (mysql_error());
            // Blanqueo variables
            $mensaje=str_replace("%1%", "$atributo - $valor ",$Was_loaded );
            $valor='';

            }
        }

?>
