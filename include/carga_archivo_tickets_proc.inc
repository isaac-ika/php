<?PHP

$operador=$_SESSION['PHD_OPERADOR'];
$operador_ape_y_nom=$_SESSION['PHD_APE_Y_NOM'];
$operador_sector_id=getSectorID($operador);
$contacto=$_SESSION['PHD_CONTACT_DEFAULT'];
$estado=$_SESSION['PHD_STATE_DEFAULT'];




$query1="SELECT * from ticket_temp";
$result1=mysql_query($query1) or die (mysql_error());
$q_filas=mysql_num_rows($result1);
while($row1 = mysql_fetch_assoc($result1))
{
	$usuario = $row1['usuario_id'];
	$ape_y_nom = $row1['ape_y_nom'];
	$area_id = $row1['area_id'];
	$piso = $row1['piso'];
	$telefono = $row1['telefono'];
	$e_mail = $row1['e_mail'];
	$asignado_a = $row1['asignado_a'];
	$asignado_a_sector = getSectorID($asignado_a);
	$prioridad = $row1['prioridad'];
	$incidente = $row1['incidente'];
	$proceso = $row1['proceso'];
	$categoria = $row1['categoria'];
	$tipo = $row1['tipo'];
	$sub_tipo = $row1['sub_tipo'];
	$estado = $row1['estado'];
	$id_abierto = $row1['id_abierto'];
	$sitio = $row1['idsitio'];

	$result=mysql_query("START TRANSACTION") or die (mysql_error());
	
	
			$query="INSERT INTO {$MyPHD}ticket VALUES
					(NULL,
					 NOW(),
					'N',
					'$operador',
					'$operador_sector_id',
					'$contacto',
					'$usuario',
					'$ape_y_nom',
					'$area_id',
					'$piso',
					'$telefono',
					'$e_mail',
					'$asignado_a',
					'$asignado_a_sector',
					'$prioridad',
					'$incidente',
					'$proceso',
					'$categoria',
					'$tipo',
					'$sub_tipo',
					'$estado',
					 NOW(),
					'$operador',
					'',
					'',
					'',
					'$operador',
					NOW(),
					'$operador',
					NOW(),
					'$id_abierto',
					'$sitio')";
			 //echo"Mando esto a la BD: ".$query;
			$query=str_replace("''","null",$query);  // coloco null en los campos vac�os
			$insert=mysql_query($query) or die (mysql_error());

			$comentario = $row1['comentario'];

			$query="SELECT LAST_INSERT_ID() as seq_ticket_id";
			$result=mysql_query($query) or die (mysql_error());
			$row = mysql_fetch_array($result);
			$_SESSION['PHD_SEQ_TICKET_ID']=$seq_ticket_id=$row['seq_ticket_id'];

			if (strlen($comentario)>1) ## Hay un comentario, se abre el seguimiento
										// There is a comment, it's open a follow up
										
				{$query="INSERT INTO {$MyPHD}sigo_ticket VALUES
						(NULL,
						$seq_ticket_id,
						NOW(),
						'$operador',
						null,
						NULL,
						NULL,
						NULL,
						'$comentario',
						'S',
						NULL,
						NULL,
						NULL,
						'$operador',
						null,
						NOW(),
						'$id_abierto',
						'$sitio')";
				$insert=mysql_query($query) or die (mysql_error());
				}
			
			$result=mysql_query("COMMIT") or die (mysql_error());
				
			## Verifico si el ticket esta asignado para mandar aviso a quien se lo asignaron.
			// Check if the ticket was assined to send an e-mail to the assigned operator.
			
			if (strlen(asignado_a)>0)
				{ 
					send_ticket($asignado_a,$seq_ticket_id,$Filtro_ticket);
				}
}

$result=mysql_query("START TRANSACTION") or die (mysql_error());
$query="DELETE FROM ticket_temp";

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
function getSectorID($operador_param)
{
$consulta="SELECT sector_id
              FROM operador
              WHERE operador_id='$operador_param'";

	  $resultado=mysql_query($consulta) or die (mysql_error());
	  $fila = mysql_fetch_assoc($resultado);
	  $ret = $fila['sector_id'];
	 return $ret;
}

?>
