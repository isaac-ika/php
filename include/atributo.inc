<?PHP
/*
    Nombre: atributo.inc
    Autor: Julio Tuozzo
    Función: Vista de administración de atributos de los casos.
    Function: Tickets attributes administration view.
    Ver: 2.12

*/
$opcion=$Attribute_admin;
include('head_frame.inc');

## Formulario de ingreso de datos del atributo.
// Attribute data input form.

echo "<body>";
require('menu.inc');
echo "<div id='contenido'>
    <div class='error'> $mensaje </div>
    <form method='post' action=$_SERVER[PHP_SELF]>
  <TABLE>
  <tr>
     $Class_attribute:
          <SELECT name='atributo'>
              <OPTION $opt_contact> $Contact </OPTION>
              <OPTION $opt_state> $State </OPTION>
              <OPTION $opt_process> $Process </OPTION>
              
              ";

        $query="SELECT valor
            FROM {$MyPHD}atributo
            WHERE atributo='$Type' AND activo='S'
            ORDER BY valor";
    $result=mysql_query($query) or die (mysql_error());

    while ($row = mysql_fetch_array($result))
       { if ($atributo==$row[valor])
            {$opt_selected="selected";
            }
         else
            {$opt_selected="";
            }

         echo "<OPTION value='$row[valor]' $opt_selected> $Subtype_of $row[valor] </OPTION> \n";
	   }


$ancho_guardar=22+(strlen($Save)*8);
$ancho_salir=22+(strlen($Home)*8);

echo "
          </SELECT>
 
    &nbsp; &nbsp;
    $Value: <input type='text' name='valor' size='50' maxlength='50' value='$valor' >  &nbsp; &nbsp;
   </tr>
</td>
     
  <TABLE>   
    <tr> 
    <td>
          $Process: <SELECT name='proceso' onChange='submit()';> 
            <option></option>";

        $query="SELECT valor
                FROM {$MyPHD}atributo
                WHERE atributo='$Process' AND activo='S'
                ORDER BY valor";
                echo $query;
        $result=mysql_query($query) or die (mysql_error());
        $existe=false;
        while ($row = mysql_fetch_array($result))
            { if ($row['valor']==$proceso)
                {$selected='selected';
                 $existe=true;
                }
            else
                {$selected='';
                }
            echo "<OPTION $selected> {$row['valor']} </OPTION> \n";
         }
         if (!$existe)
            {echo "<OPTION selected> $_POST[proceso] </OPTION> \n";
            }
$proceso=$_POST['proceso'];


echo
"               </SELECT>
       
    </td>


    <td> 
    &nbsp; &nbsp;
    $Value:</td>  <td><input type='text' name='valor_atributo' size='50' maxlength='50' value='$valor_atributo' >  &nbsp; &nbsp;
    </td>
  </tr>
  </TABLE>

<TABLE>
<tr> 
    <td>
          $Category: <SELECT name='categoria' onChange='submit()';> 
            <option></option>";
            $query="SELECT valor
                FROM {$MyPHD}atributo
                WHERE atributo='$proceso' AND activo='S'
                ORDER BY valor";
                echo $query;
        $result=mysql_query($query) or die (mysql_error());
        $existe=false;
        while ($row = mysql_fetch_array($result))
            { if ($row['valor']==categoria)
                {$selected='selected';
                 $existe=true;
                }
            else
                {$selected='';
                }
            echo "<OPTION $selected> {$row['valor']} </OPTION> \n";
         }
         if (!$existe)
            {echo "<OPTION selected> $_POST[categoria] </OPTION> \n";
            }

            echo "
            </SELECT>
          </td>
    <td>
    &nbsp; &nbsp;
    $Value: </td>  <td> <input type='text' name='valor_subarea' size='50' maxlength='50' value='$valor_subarea' >  &nbsp; &nbsp;
  </td>
</tr>
</TABLE>";

$categoria=$_POST['categoria'];
echo "
<TABLE>
<tr> 
    <td>
          $Type: <SELECT name='tipo' onChange='submit()';> 
            <option></option>";
            $query="SELECT valor
                FROM {$MyPHD}atributo
                WHERE atributo='$categoria' AND activo='S'
                ORDER BY valor";
                echo $query;
        $result=mysql_query($query) or die (mysql_error());
        $existe=false;
        while ($row = mysql_fetch_array($result))
            { if ($row['valor']==$tipo)
                {$selected='selected';
                 $existe=true;
                }
            else
                {$selected='';
                }
            echo "<OPTION $selected> {$row['valor']} </OPTION> \n";
         }
         if (!$existe)
            {echo "<OPTION selected> $_POST[tipo] </OPTION> \n";
            }

            echo "
            </SELECT>
      </td>

      <td>
      &nbsp; &nbsp;
      $Value: </td>  <td><input type='text' name='valor_tipo' size='50' maxlength='50' value='$valor_tipo' >  &nbsp; &nbsp;
    </td>
  </tr>
</TABLE>";

    echo "

    <TABLE border='0' cellspacing='1' cellpadding='5' width='100%'>
             <tr>
              <td align='right'>
               <input class='boton_guardar' style='width: {$ancho_guardar}px;' type='submit' value='$Save' name='guardar'>
              </td>
              <td align='right' >
               <input class='boton_salir' style='width: {$ancho_salir}px;' type='submit' value='$Home' name='salir'>
              </td>
             </tr>
           </TABLE>
   </FORM>";

## Muestro los datos de los atributos
// Show the attribute data

echo "
 <iframe src='atributo_list.php?orden=$orden&sentido=$sentido&pagina=$pagina&q_registros=$q_registros' onLoad='this.style.height=document.body.clientHeight-this.offsetTop-75;' />


  </body>
</html>";


?>

