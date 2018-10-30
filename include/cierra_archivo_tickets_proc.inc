<?PHP

$operador=$_SESSION['PHD_OPERADOR'];
$operador_ape_y_nom=$_SESSION['PHD_APE_Y_NOM'];

$query1="SELECT * from sigo_ticket_temp";
$result1=mysql_query($query1) or die (mysql_error());
$q_filas=mysql_num_rows($result1);
while($row1 = mysql_fetch_assoc($result1))
{
	$update="UPDATE {$MyPHD}ticket SET ";
	
	$seq_ticket_id = $row1['seq_ticket_id'];
	$comentario = $row1['comentario'];
	$asignado_a = $row1['asignado_a'];
	$estado = $row1['estado'];

	$result=mysql_query("START TRANSACTION") or die (mysql_error());
	
	
	if ($comentario!= '' && $asignado_a !='') ## Hay un comentario, se abre el seguimiento
	// There is a comment, it's open a follow up
	{
		$query="SELECT * 
		FROM  sigo_ticket 
		WHERE seq_ticket_id =$seq_ticket_id AND campo_cambiado = '$Assigned_to'
		ORDER BY seq_sigo_ticket_id DESC 
		LIMIT 1";
		$result = mysql_query($query) or die (mysql_error());
		$row = mysql_fetch_assoc($result);
		if (!$row){
			$query="SELECT sigo_ticket.*, ticket.asignado_a
			FROM  sigo_ticket 
			INNER JOIN ticket ON sigo_ticket.seq_ticket_id = ticket.seq_ticket_id
			WHERE sigo_ticket.seq_ticket_id =$seq_ticket_id
			ORDER BY seq_sigo_ticket_id DESC 
			LIMIT 1";
			$result = mysql_query($query) or die (mysql_error());
			$row = mysql_fetch_assoc($result);

			$asignado_a_ant = $row['asignado_a'];
			$visible = $row['visible'];
			if($visible == null || $visible == '')
			{
			   $visible= 'N';
			}
			$id_abierto = $row['id_abierto'];
			$sitio = $row['idsitio'];

			if($asignado_a != $asignado_a_ant){
				$query="INSERT INTO {$MyPHD}sigo_ticket VALUES
				(NULL,
				$seq_ticket_id,
				NOW(),
				'$operador',
				NULL,
				'$Assigned_to',
				'$asignado_a_ant',
				'$asignado_a',
				'$comentario',
				'$visible',
				NULL,
				NULL,
				NULL,
				'$operador',
				null,
				NOW(),
				'$id_abierto',
				'$sitio')";
				$query=str_replace("''","null",$query);  // coloco null en los campos vac�os
				$insert=mysql_query($query) or die (mysql_error());
				$update.="asignado_a='$asignado_a', ";
				send_ticket($asignado_a,$seq_ticket_id,$Filtro_ticket);
			}else{
				$query="INSERT INTO {$MyPHD}sigo_ticket VALUES
				(NULL,
				$seq_ticket_id,
				NOW(),
				'$operador',
				NULL,
				NULL,
				NULL,
				NULL,
				'$comentario',
				'$visible',
				NULL,
				NULL,
				NULL,
				'$operador',
				null,
				NOW(),
				'$id_abierto',
				'$sitio')";
				$query=str_replace("''","null",$query);  // coloco null en los campos vac�os
				$insert=mysql_query($query) or die (mysql_error());
			}
		}else{
			$asignado_a_ant = $row['valor_actual'];
			$visible = $row['visible'];

			if($visible == null || $visible == '')
			{
			   $visible= 'N';
			}
			$id_abierto = $row['id_abierto'];
			$sitio = $row['idsitio'];
	
			if($asignado_a != $asignado_a_ant){
				$query="INSERT INTO {$MyPHD}sigo_ticket VALUES
				(NULL,
				$seq_ticket_id,
				NOW(),
				'$operador',
				NULL,
				'$Assigned_to',
				'$asignado_a_ant',
				'$asignado_a',
				'$comentario',
				'$visible',
				NULL,
				NULL,
				NULL,
				'$operador',
				null,
				NOW(),
				'$id_abierto',
				'$sitio')";
				$query=str_replace("''","null",$query);  // coloco null en los campos vac�os
				$insert=mysql_query($query) or die (mysql_error());
				$update.="asignado_a='$asignado_a', ";

				send_ticket($asignado_a,$seq_ticket_id,$Filtro_ticket);
			}else{
				$query="INSERT INTO {$MyPHD}sigo_ticket VALUES
				(NULL,
				$seq_ticket_id,
				NOW(),
				'$operador',
				NULL,
				NULL,
				NULL,
				NULL,
				'$comentario',
				'$visible',
				NULL,
				NULL,
				NULL,
				'$operador',
				null,
				NOW(),
				'$id_abierto',
				'$sitio')";
				$query=str_replace("''","null",$query);  // coloco null en los campos vac�os
				$insert=mysql_query($query) or die (mysql_error());
			}
		}
	}
	else if ($comentario !='' && $asignado_a == ''){
		$query="SELECT * 
		FROM  sigo_ticket 
		WHERE seq_ticket_id =$seq_ticket_id
		ORDER BY seq_sigo_ticket_id DESC 
		LIMIT 1";
		$result = mysql_query($query) or die (mysql_error());
		$row = mysql_fetch_assoc($result);

		
		$visible = $row['visible'];

			if($visible == null || $visible == '')
			{
			   $visible= 'N';
			}
		$id_abierto = $row['id_abierto'];
		$sitio = $row['idsitio'];
				$query="INSERT INTO {$MyPHD}sigo_ticket VALUES
			(NULL,
			$seq_ticket_id,
			NOW(),
			'$operador',
			NULL,
			NULL,
			NULL,
			NULL,
			'$comentario',
			'$visible',
			NULL,
			NULL,
			NULL,
			'$operador',
			null,
			NOW(),
			'$id_abierto',
			'$sitio')";
			$query=str_replace("''","null",$query);  // coloco null en los campos vac�os
			$insert=mysql_query($query) or die (mysql_error());
			}		
	else if($comentario =='' && $asignado_a != ''){

		$query="SELECT * 
		FROM  sigo_ticket 
		WHERE seq_ticket_id =$seq_ticket_id AND campo_cambiado = '$Assigned_to'
		ORDER BY seq_sigo_ticket_id DESC 
		LIMIT 1";
		$result = mysql_query($query) or die (mysql_error());
		$row = mysql_fetch_assoc($result);
		
		if(!$row){
			$query="SELECT sigo_ticket.*, ticket.asignado_a
			FROM  sigo_ticket 
			INNER JOIN ticket ON sigo_ticket.seq_ticket_id = ticket.seq_ticket_id
			WHERE sigo_ticket.seq_ticket_id =$seq_ticket_id
			ORDER BY seq_sigo_ticket_id DESC 
			LIMIT 1";
			$result = mysql_query($query) or die (mysql_error());
			$row = mysql_fetch_assoc($result);

			$asignado_a_ant = $row['asignado_a'];
			$visible = $row['visible'];

			if($visible == null || $visible == '')
			{
			   $visible= 'N';
			}
			$id_abierto = $row['id_abierto'];
			$sitio = $row['idsitio'];

			if($asignado_a != $asignado_a_ant){
				$query="INSERT INTO {$MyPHD}sigo_ticket VALUES
				(NULL,
				$seq_ticket_id,
				NOW(),
				'$operador',
				NULL,
				'$Assigned_to',
				'$asignado_a_ant',
				'$asignado_a',
				'$comentario',
				'$visible',
				NULL,
				NULL,
				NULL,
				'$operador',
				null,
				NOW(),
				'$id_abierto',
				'$sitio')";
				$query=str_replace("''","null",$query);  // coloco null en los campos vac�os
				$insert=mysql_query($query) or die (mysql_error());
				$update.="asignado_a='$asignado_a', ";

				send_ticket($asignado_a,$seq_ticket_id,$Filtro_ticket);
			}
		}else{
			$asignado_a_ant = $row['valor_actual'];
			$visible = $row['visible'];

			if($visible == null || $visible == '')
			{
			   $visible= 'N';
			}
			$id_abierto = $row['id_abierto'];
			$sitio = $row['idsitio'];
	
			if($asignado_a != $asignado_a_ant){
				$query="INSERT INTO {$MyPHD}sigo_ticket VALUES
				(NULL,
				$seq_ticket_id,
				NOW(),
				'$operador',
				NULL,
				'$Assigned_to',
				'$asignado_a_ant',
				'$asignado_a',
				'$comentario',
				'$visible',
				NULL,
				NULL,
				NULL,
				'$operador',
				null,
				NOW(),
				'$id_abierto',
				'$sitio')";
				$query=str_replace("''","null",$query);  // coloco null en los campos vac�os
				$insert=mysql_query($query) or die (mysql_error());
				$update.="asignado_a='$asignado_a', ";

				send_ticket($asignado_a,$seq_ticket_id,$Filtro_ticket);
			}
		}

	}	
			
			$query="SELECT * 
			FROM  sigo_ticket 
			WHERE seq_ticket_id =$seq_ticket_id AND campo_cambiado = '$State'
			ORDER BY seq_sigo_ticket_id DESC 
			LIMIT 1";
			$result = mysql_query($query) or die (mysql_error());
			$row = mysql_fetch_assoc($result);
			if(!$row)
			{
				$query="SELECT sigo_ticket.*, ticket.estado
				FROM  sigo_ticket 
				INNER JOIN ticket ON sigo_ticket.seq_ticket_id = ticket.seq_ticket_id
				WHERE sigo_ticket.seq_ticket_id =$seq_ticket_id
				ORDER BY seq_sigo_ticket_id DESC 
				LIMIT 1";
				$result = mysql_query($query) or die (mysql_error());
				$row = mysql_fetch_assoc($result);

				$estado_ant = $row['estado'];
				$visible = $row['visible'];

			if($visible == null || $visible == '')
			{
			   $visible= 'N';
			}
				$id_abierto = $row['id_abierto'];
				$sitio = $row['idsitio'];
				

				if($estado != $estado_ant){
					$query="INSERT INTO {$MyPHD}sigo_ticket VALUES
				(NULL,
				$seq_ticket_id,
				NOW(),
				'$operador',
				NULL,
				'$State',
				'$estado_ant',
				'$estado',
				NULL,
				'$visible',
				NULL,
				NULL,
				NULL,
				'$operador',
				null,
				NOW(),
				'$id_abierto',
				'$sitio')";
				//echo"Mando esto a la BD: ".$query;
				$query=str_replace("''","null",$query);  // coloco null en los campos vac�os
				$insert=mysql_query($query) or die (mysql_error());
				$update.="estado='$estado', ";
				$update.="fecha_ultimo_estado=NOW(), ";
				$update.="operador_ultimo_estado='$operador', ";
				}
			} 
			else
			{
				$estado_ant = $row['valor_actual'];
				$visible = $row['visible'];

			if($visible == null || $visible == '')
			{
			   $visible= 'N';
			}
				$id_abierto = $row['id_abierto'];
				$sitio = $row['idsitio'];
				
				if($estado != $estado_ant){
					$query="INSERT INTO {$MyPHD}sigo_ticket VALUES
				(NULL,
				$seq_ticket_id,
				NOW(),
				'$operador',
				NULL,
				'$State',
				'$estado_ant',
				'$estado',
				NULL,
				'$visible',
				NULL,
				NULL,
				NULL,
				'$operador',
				null,
				NOW(),
				'$id_abierto',
				'$sitio')";
				//echo"Mando esto a la BD: ".$query;
				$query=str_replace("''","null",$query);  // coloco null en los campos vac�os
				$insert=mysql_query($query) or die (mysql_error());
				$update.="estado='$estado', ";
				$update.="fecha_ultimo_estado=NOW(), ";
				$update.="operador_ultimo_estado='$operador', ";
				}
			}
			$donde_hay_coma=strrpos($update,",");
			if ($donde_hay_coma>0)
			{
				$update.=" update_oper='$operador', update_datetime=NOW() WHERE seq_ticket_id=$seq_ticket_id";
				$actualizo=mysql_query($update) or die (mysql_error());
			}
			## Verifico si el ticket esta asignado para mandar aviso a quien se lo asignaron.
			// Check if the ticket was assined to send an e-mail to the assigned operator.
			$result=mysql_query("COMMIT") or die (mysql_error());
				
}

$result=mysql_query("START TRANSACTION") or die (mysql_error());
$query="DELETE FROM sigo_ticket_temp";

$result=mysql_query($query) or die (mysql_error());

$result=mysql_query("COMMIT") or die (mysql_error());
unset($_GET);
$proceso_ok=str_replace("%1%",$q_filas,$File_loaded);
$proceso_ok="<SCRIPT LANGUAGE='JavaScript'> \n
var proceso = '".$proceso_ok."';
window.alert('' + proceso);
window.location = '/mesaAyuda/novedades.php';
</SCRIPT>";
$_SESSION['MASSIVE_TICKET']= true;

?>
