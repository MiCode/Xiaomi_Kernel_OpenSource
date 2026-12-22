# -*- coding: utf-8 -*-
import sqlite3 as sq

from common.util import *


class SqlBase:
    def __init__(self):
        self.tb_name = "Parse_Timestamp"
        self.tb_time_stamp = "time_stamp"
        self.tb_time = "time"
        self.tb_line = "line"
        self.tb_str = "str"
        self.logger = log
        self.conn = None
        self.cur = None
        self.path = None

    def create_new_table(self, path):
        """
        help : remove the old database and create a new database named @path.
               Then create a table named Parse_Timestamp to save source log file information.
        usage : create(database_path)
        return : connection,cursor
        """
        # remove the old database
        if os.path.exists(path):
            self.logger.info("database is exists!")
            os.remove(path)

        self.path = path
        # create a database
        self.conn = sq.connect(path)
        if self.conn is None:
            self.logger.info("Database opened fail!")
            return None, None
        self.logger.info("Database opened successfully!")
        self.cur = self.conn.cursor()

        # Check if the table exists and delete it if it does
        self.cur.execute('drop table if exists {}'.format(self.tb_name))
        self.cur.execute("select name from sqlite_master where type='table' order by name")
        table_info = self.cur.fetchall()
        if len(table_info) != 0:
            self.logger.info("table name info  = {}".format(table_info))
            if self.tb_name in table_info[0]:
                self.cur.execute("DROP TABLE {}".format(self.tb_name))

        # create table
        # INT PRIMARY KEY NOT NULL,
        self.cur.execute('''CREATE TABLE {}
               ({} INT NOT NULL,
                {} CHAR NOT NULL,
                {} INT NOT NULL,
                {} CHAR NOT NULL,
                {} INT NOT NULL
                );'''.format(self.tb_name, self.tb_time_stamp, self.tb_time, self.tb_line, self.tb_str,
                             'no_need_convert'))

        self.conn.commit()
        self.cur.execute("select name from sqlite_master where type='table' order by name")
        table_name = self.cur.fetchall()
        self.logger.info("table name info  = {}".format(table_name))

    def executemany(self, sql, values_list):
        self.cur.executemany(sql, values_list)
        self.conn.commit()

    def close_db(self):
        self.cur.close()
        self.conn.close()

    def executeone(self, sql):
        self.cur.execute(sql)

    def remove_db(self):
        """
        :return: None
        """
        if os.path.exists(self.path):
            os.remove(self.path)
            self.logger.info("remove database is success!")
