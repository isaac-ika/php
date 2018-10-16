<?PHP

$opcion=$Load_tickets;
$ancho_eliminar=22+(strlen($Cancel_file)*7);
$ancho_salir=22+(strlen($Home)*9);
$ancho_cargar=22+(strlen($Load)*9);

require('head.inc');
echo "<body>";
require('menu.inc');
echo "<div id='contenido'>";


echo " <form method='post' action='{$_SERVER['PHP_SELF']}?orden=$orden&sentido=$sentido&pagina=$pagina&q_registros=$q_registros'>

	   <div class='caja' style='text-align:center'>
			<span style='position:absolute; left:50px'>
			   <input class='boton_eliminar' style='width: {$ancho_eliminar}px;' type='submit' value='$Cancel_file' name='eliminar' onclick='return confirm(\"$Are_you_sure_cancel_file\")'/>
		    </span>
    	<input class='boton_guardar' style='width: {$ancho_cargar}px;' type='submit' value='$Load' name='cierra_procesar_tickets' onclick='return confirm(\"$Are_you_sure_load_file\")'/>

               <span style='position:absolute; right:50px'> 
			   		<input class='boton_salir' style='width: {$ancho_salir}px;' type='submit' value='$Home' name='inicio' />
               </span>
               <br />$Explain_load_ticket
    </div> <br />";
    
require('ant_123_prox.inc');  ## Línea que muestra <Ant | 1 2 3..... | Prox>
                              // Line that shows <Prev | 1 2 3 ..... | Prox>
echo "
    <table border='0' cellspacing='1' cellpadding='2' width='100%'>
    <tr>
  	 <th nowrap='nowrap'> <a href={$_SERVER['PHP_SELF']}?pagina=1&q_registros=$q_registros&orden=seq_ticket_id&sentido=$sen_seq_ticket_id>Id $Ticket </a> $arr_seq_ticket_id  </th>
     <th nowrap='nowrap'> <a href={$_SERVER['PHP_SELF']}?pagina=1&q_registros=$q_registros&orden=comentario&sentido=$sen_comentario> $Comment </a> $arr_comentario </th> 
	 <th nowrap='nowrap'> <a href={$_SERVER['PHP_SELF']}?pagina=1&q_registros=$q_registros&orden=asignado_a&sentido=$sen_asignado_a> $Assigned_to </a> $arr_asignado_a </th>
	 <th nowrap='nowrap'> <a href={$_SERVER['PHP_SELF']}?pagina=1&q_registros=$q_registros&orden=estado&sentido=$sen_estado> $State </a> $arr_estado </th>
    </tr>";
    
  
    $color[0]='class=b_linea_1';
    $color[1]='class=b_linea_2';
    $J=0;
    while ($row = mysql_fetch_array($result))
	{ ## Le doy forma al vector de los datos
      // Formating the data vector.

      foreach($row as $clave => $valor)
           {//$row[$clave]=htmlentities($row[$clave],ENT_QUOTES,"ISO-8859-1"); Saco esto por ahora para que se vea el cuerpo del correo
           }
      $J++;
	  $J=$J % 2;
	  echo "<tr $color[$J]>
      <td nowrap='nowrap'> {$row['seq_ticket_id']} </td>
      <td style='text-align:center;'> {$row['comentario']} </td>
      <td> {$row['asignado_a']} </td>
      <td> {$row['estado']} </td>
        </tr>";
        

	}    

echo "</table>
    </form>
<strong>$Total: $q_registros</strong>";

require('ant_123_prox.inc');  ## Línea que muestra <Ant | 1 2 3..... | Prox>
                              // Line that shows <Prev | 1 2 3 ..... | Prox>

echo    "</div>
  </body>
</html>";


?>
