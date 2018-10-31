<?PHP
/*
    Nombre: carga_archivo_tickets_load.inc
    Autor: Julio Tuozzo jtuozzo@p-hd.com.ar
    Función: Proceso que carga el archivo CSV en la tabla usuario_area_tmp
    Function: Load CSV file in the usuario_area_tmp 
    Ver: 2.12
*/


// Valido que haya algún archivo y que el tamaño no sea mayor al permitido
$archivo = $_FILES["archivo_ticket_csv"]["tmp_name"];
$tamanio_archivo = $_FILES["archivo_ticket_csv"]["size"];
$tipo_archivo = $_FILES["archivo_ticket_csv"]["type"];
$nombre_archivo = $_FILES["archivo_ticket_csv"]["name"];

$delimitador=$_POST['delimitador'];

if (strlen($nombre_archivo)<1) // valido que se haya ingresado un archivo
        {$mensaje=$mensaje."$UPR_error_found $Attach_file";
        }
elseif($tamanio_archivo>$_SESSION['PHD_MAX_ATTACH']) // verifico que el tamaño del archivo adjunto no sea mayor a $_SESSION[PHD_MAX_ATTACH].
	    {
 $Big_attach=str_replace("%1%",$text_max_attach,$Big_attach );
    	  $mensaje.="$Big_attach";
    	}
elseif ($tamanio_archivo<1) // valido que exista el archivo
        {$No_attach=str_replace("%1%"," $nombre_archivo ",$No_attach );
         $mensaje.="$UPR_error_found $No_attach";
	}
elseif($tipo_archivo != 'application/vnd.ms-excel'/* || $tipo_archivo != 'text/csv'*/)
	{
		$mensaje.="$UPR_error_found EL FORMATO DEL ARCHIVO NO ES EL CORRECTO";
	}
else
	{// Guardo el archivo CSV en un temporal
		$ruta=substr($_SERVER['SCRIPT_FILENAME'],0,strrpos($_SERVER['SCRIPT_FILENAME'],"/"));
		$ruta=$ruta."/tickets_upload/";
		
		if(!file_exists($ruta)){
			mkdir($ruta,0777,true);
		}
		if(!is_readable($ruta))
                {
			$mensaje.="$UPR_error_found $No_upload_folder";
                }
		$archivo_upload=date("Y_m_d_H_i_s");
		$archivo_upload=$ruta.$archivo_upload.".csv";
		$fp = fopen($archivo,"r+");
		$fphd = fread($fp, $tamanio_archivo);
		fclose($fp);
		$fp = fopen($archivo_upload,"w+");
		$f700 = fwrite($fp,$fphd);
		fclose($fp);
		

		$file = fopen($archivo_upload,"r");
				while(($row1 = fgetcsv($file))!= FALSE){
						
						for($i= 0;$i<count($row1);$i++)
						{
							$rowi = trim($row1[$i]);
							$array[] = $rowi;
							
						}
						$result=mysql_query("START TRANSACTION") or die (mysql_error());
						$query = "INSERT INTO {$MyPHD}ticket_temp VALUES
							('$array[0]',
							'$array[1]',
							'$array[2]',
							'$array[3]',
							'$array[4]',
							'$array[5]',
							'$array[6]',
							'$array[7]',
							'$array[8]',
							'$array[9]',
							'$array[10]',
							'$array[11]',
							'$array[12]',
							'$array[13]',
							'$array[14]',
							'$array[15]',
							'$array[16]'
							)";
							$insert=mysql_query($query) or die (mysql_error());	
							unset($array);
				}
		/*		
		// Lo cargo en la tabla de archivos.
		$result=mysql_query("START TRANSACTION") or die (mysql_error());
		$query="LOAD DATA LOW_PRIORITY LOCAL INFILE '$archivo_upload' 
		REPLACE
		INTO TABLE ticket_temp
		FIELDS TERMINATED BY '$delimitador'
		OPTIONALLY ENCLOSED BY '\"'
		(usuario_id,
		 ape_y_nom,
		 area_id,
		 piso,
		 telefono,
		 e_mail,
		 incidente,
		 comentario,
		 prioridad,
		 asignado_a,
		 idSitio,
		 proceso,
		 categoria,
		 tipo,
		 sub_tipo,
		 estado,
		 id_abierto)";

		$insert=mysql_query($query) or die (mysql_error());
		 */
		 // Elimino las claves vacías
		## Delete the empties keys
	
		  $query="DELETE FROM ticket_temp
		 WHERE LENGTH(usuario_id)=0 OR LENGTH(area_id)=0
		 OR LENGTH(ape_y_nom)=0";
	
		 $result=mysql_query($query) or die (mysql_error());
	
		 $result=mysql_query("COMMIT") or die (mysql_error());

	}
	

?>
