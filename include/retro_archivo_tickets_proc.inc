<?PHP

$operador=$_SESSION['PHD_OPERADOR'];
$operador_ape_y_nom=$_SESSION['PHD_APE_Y_NOM'];

$query1="SELECT * from retro_temp";
$result1=mysql_query($query1) or die (mysql_error());
$q_filas=mysql_num_rows($result1);
while($row1 = mysql_fetch_assoc($result1))
{	
	$seq_ticket_id = $row1['seq_ticket_id'];
	$comentario = $row1['comentario'];

	$query="SELECT * FROM sigo_ticket WHERE seq_ticket_id =$seq_ticket_id ORDER BY seq_sigo_ticket_id DESC LIMIT 1";
	$result = mysql_query($query) or die (mysql_error());
	$row = mysql_fetch_assoc($result);
	if ($row){ 
		$visible= $row['visible'];

			if($visible == '' || $visible == null)
			{
			   $visible= 'N';
			}
		$id_abierto = $row['id_abierto'];
		$idsitio = $row['sitio'];
		$result=mysql_query("START TRANSACTION") or die (mysql_error());
		$query="INSERT INTO {$MyPHD}sigo_ticket VALUES
                (null,
		 $seq_ticket_id,
                 NOW(),
                 '$_SESSION[PHD_OPERADOR]',
                 null,
                 null,
                 null,
                 null,
                 '$comentario',
                 '$visible',
                 null,
                 null,
                 null,
                 '$_SESSION[PHD_OPERADOR]',
                 null,
                 NOW(),
                 '$id_abierto',
                 '$idsitio')";
		$query=str_replace("''","null",$query);  
		// coloco null en los campos vac?os
		$insert=mysql_query($query) or die (mysql_error());
		$result=mysql_query("COMMIT") or die (mysql_error());
	}
}	
$result=mysql_query("START TRANSACTION") or die (mysql_error());
$query="DELETE FROM retro_temp";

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
