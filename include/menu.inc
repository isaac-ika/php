<?PHP
/*
    Nombre: menu.inc
    Autor: Julio Tuozzo jtuozzo@p-hd.com.ar
    Funci�n: L�nea del men� principal
    Function: Main menu line
    Ver: 2.12
*/

echo "
<script type='text/javascript' src='menu_ie6.js'></script>
<table border='0' align='center' cellspacing='0' cellpadding='0' width='100%'  id='encabezado'>
<tr>
<td  width='180'><a href='http://www.caepccm.df.gob.mx/'><img src='./images/phd_150_20.gif' border='0' alt='Mesa de Ayuda C5' title='Mesa de Ayuda C5'/></a></td>
<td style='text-align:center; vertical-align:bottom'>$opcion</td>
<td style='text-align:right; vertical-align:bottom'>
    

</td>
</tr>
</table>


<div id='menu'>
<ul>
    <li><a href='index.php'>$Home</a></li>
    <li><a href='#'>$New_ticket</a>
        <ul>
            <li><a href='ticket_insert.php'>$Create_ticket</a></li>
            <li><a href='carga_archivo_tickets.php'>$Upload_tickets</a></li>
            <li><a href='retro_archivo_tickets.php'>Retro Masiva</a></li>
            <li><a href='cierra_archivo_tickets.php'>Cierre Masivo</a></li>
        </ul>
    </li>
    <li><a href='#'>$Consults</a>
	   <ul>
	    <li><a href='novedades.php'>$News</a></li>
	    <li><a href='consulta.php'>$Advanced_query</a></li>
	   </ul> 
    </li>
	<li><a href='solic_list.php'>$Management_requests</a></li>
    <li><a href='clave_chg.php'>$Passwd_change</a></li>";
if ($_SESSION['PHD_NIVEL']==20)
    {echo "<li><a href='#'>$Administration</a>
      <ul>
        <li><a href='area.php'>$Areas</a></li>
        <li><a href='usuario.php'>$Users</a></li>
        <li><a href='carga_usuario_area.php'>$Load_users</a></li>
        <li><a href='atributo.php'>$Attributes</a></li>
        <li><a href='parametro.php'>$Parameters</a></li>
        <li><a href='sector.php'>$Sectors</a></li>
        <li><a href='operador.php'>$Operators</a></li>
        <li><a href='e_mail_error.php'>$E_mail_error_log</a></li>
      </ul>
    </li>";
    }
echo "<li style='float:right; margin-right:30px'><a href='login.php'>$Exit</a></li>
</ul>
</div>";


?>

